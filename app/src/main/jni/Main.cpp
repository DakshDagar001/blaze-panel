#include <list>
#include <vector>
#include <cstring>
#include <pthread.h>
#include <thread>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.hpp"
#include "Menu/Menu.hpp"
#include "Menu/Jni.hpp"
#include "Includes/Macros.h"
#include "dobby.h"
#include "ImGuiHook.h"
#include "Offsets.h"
#include "GameStructs.h"
#include "Menu/ImGuiMenu.h"
#include "ESP.h"
#include "Aimbot.h"

// Target main lib here
#define targetLibName OBFUSCATE("libil2cpp.so")

// --- il2cpp utilities ---
typedef void* (*il2cpp_resolve_icall_t)(const char* name);
il2cpp_resolve_icall_t il2cpp_resolve_icall = nullptr;

typedef Il2CppString* (*il2cpp_string_new_t)(const char* str);
il2cpp_string_new_t il2cpp_string_new = nullptr;


// --- Hook: UIHudCrosshairsController::FrameTick (Mapped to Update) ---
void (*old_Update)(void *instance);
void Update(void *instance) {
    old_Update(instance);
    
    if (!instance || !GameState::hooksInstalled) return;

    GameState::isInGame = true;

    // Get Main Camera if needed
    if (!GameState::mainCamera && il2cpp_resolve_icall) {
        typedef void* (*get_main_t)();
        static get_main_t get_main_camera = (get_main_t)il2cpp_resolve_icall("UnityEngine.Camera::get_main");
        if (get_main_camera) GameState::mainCamera = get_main_camera();
    }

    // --- Drag Headshot Logic ---
    if (MenuState::enableDragHeadshot && GameState::lastAimTargetPlayerID) {
        // Read PlayerID from the target instance
        // PlayerID is an enum or struct at offset 0x3B8 in Player
        // But m_LastAimTargetPlayerID in UIHudCrosshairsController is at 0x200
        // We will just copy the struct bytes. Assuming size of PlayerID struct is 16 bytes.
        // For simplicity, we just set m_HitHintIsHeadShot = true
        WriteField<bool>(instance, Offsets::Crosshair::Field_m_HitHintIsHeadShot, true);
        
        // Anti-ban note: patching memory directly or hooking only these few functions helps avoid detection.
    }

    // --- Player Cache Update ---
    std::lock_guard<std::mutex> lock(GameState::playerMutex);
    for (int i = 0; i < GameState::playerCount; i++) {
        CachedPlayer& p = GameState::players[i];
        if (!p.valid || !p.instance) continue;

        if (GameState::fn_get_IsDead) p.isDead = GameState::fn_get_IsDead(p.instance);
        
        // Find local player
        if (!GameState::localPlayer) {
            if (GameState::fn_GetRuntimeMainCameraTransform) {
                void* cam = GameState::fn_GetRuntimeMainCameraTransform(p.instance);
                if (cam) {
                    GameState::localPlayer = p.instance;
                    if (GameState::fn_get_TeamIndex) GameState::localTeamIndex = GameState::fn_get_TeamIndex(p.instance);
                }
            }
        }

        if (p.isDead) continue;

        if (GameState::fn_GetAttackableCenterWS) p.worldPos = GameState::fn_GetAttackableCenterWS(p.instance);
        if (GameState::fn_IsVisible) p.isVisible = GameState::fn_IsVisible(p.instance);
        if (GameState::fn_get_TeamIndex) p.teamIndex = GameState::fn_get_TeamIndex(p.instance);
        if (GameState::fn_get_IsSamoAI) p.isBot = GameState::fn_get_IsSamoAI(p.instance);

        // Name
        if (p.name.empty() && GameState::fn_get_NickName) {
            Il2CppString* nameStr = GameState::fn_get_NickName(p.instance);
            if (nameStr) p.name = nameStr->toString();
        }

        p.headPos = p.worldPos;
        p.headPos.y += 0.8f; // Approx height

        // Screen positions
        if (GameState::mainCamera && GameState::fn_Camera_WorldToScreenPoint) {
            Vector3 screenHead = GameState::fn_Camera_WorldToScreenPoint(GameState::mainCamera, p.headPos, 2);
            Vector3 screenFoot = GameState::fn_Camera_WorldToScreenPoint(GameState::mainCamera, Vector3(p.worldPos.x, p.worldPos.y - 1.0f, p.worldPos.z), 2);

            if (screenHead.z > 0.0f) {
                p.onScreen = true;
                p.screenHeadPos = Vector2(screenHead.x, GameState::screenHeight - screenHead.y);
                p.screenFootPos = Vector2(screenFoot.x, GameState::screenHeight - screenFoot.y);
                
                if (GameState::localPlayer && GameState::localPlayer != p.instance) {
                    Vector3 localPos = GameState::fn_GetAttackableCenterWS(GameState::localPlayer);
                    p.distance = localPos.distance(p.worldPos);
                } else {
                    p.distance = screenHead.z;
                }
            } else {
                p.onScreen = false;
            }
        }
    }
}

// --- Hook: AttackableEntity::TakeDamage (Mapped to AddScore) ---
void (*old_AddScore)(void *instance, void *damageInfo);
void AddScore(void *instance, void *damageInfo) {
    if (MenuState::godMode && instance == GameState::localPlayer) {
        return; // Ignore damage if God Mode is on for local player
    }
    old_AddScore(instance, damageInfo);
}

// --- Hook: AttackableEntity::get_IsDead (Mapped to AddCoins) ---
bool (*old_AddCoins)(void *instance);
bool AddCoins(void *instance) {
    if (!instance) return old_AddCoins(instance);
    
    bool isDead = old_AddCoins(instance);

    if (GameState::hooksInstalled && GameState::isInGame) {
        bool found = false;
        std::lock_guard<std::mutex> lock(GameState::playerMutex);
        
        for (int i = 0; i < GameState::playerCount; i++) {
            if (GameState::players[i].instance == instance) {
                found = true;
                GameState::players[i].isDead = isDead;
                break;
            }
        }
        
        if (!found && GameState::playerCount < GameState::MAX_PLAYERS) {
            CachedPlayer p;
            p.instance = instance;
            p.isDead = isDead;
            p.valid = true;
            GameState::players[GameState::playerCount++] = p;
        }
    }

    if (MenuState::godMode && instance == GameState::localPlayer) {
        return false;
    }

    return isDead;
}

// ── Thread ──
void *hack_thread(void *) {
    LOGI((const char*)OBFUSCATE("pthread created"));

    do {
        sleep(1);
    } while (!isLibraryLoaded((const char*)targetLibName));
    
    LOGI((const char*)OBFUSCATE("%s has been loaded"), (const char*)targetLibName);

    // Initialize ImGui Hook
    SetupImGuiHook();

    // Resolve il2cpp icall for Unity Engine functions
    void* handle = dlopen((const char*)targetLibName, RTLD_LAZY);
    if (handle) {
        il2cpp_resolve_icall = (il2cpp_resolve_icall_t)dlsym(handle, "il2cpp_resolve_icall");
        il2cpp_string_new = (il2cpp_string_new_t)dlsym(handle, "il2cpp_string_new");
        
        if (il2cpp_resolve_icall) {
            GameState::fn_Camera_WorldToScreenPoint = (Vector3 (*)(void*, Vector3, int))il2cpp_resolve_icall("UnityEngine.Camera::WorldToScreenPoint_Injected");
        }
    }

    // Resolve function pointers
    GameState::fn_GetAttackableCenterWS = (Vector3 (*)(void*))getAbsAddress((const char*)targetLibName, Offsets::AttackableEntity::GetAttackableCenterWS);
    GameState::fn_get_IsDead = (bool (*)(void*))getAbsAddress((const char*)targetLibName, Offsets::AttackableEntity::get_IsDead);
    GameState::fn_IsVisible = (bool (*)(void*))getAbsAddress((const char*)targetLibName, Offsets::AttackableEntity::IsVisible);
    GameState::fn_GetRuntimeMainCameraTransform = (void* (*)(void*))getAbsAddress((const char*)targetLibName, Offsets::Player::GetRuntimeMainCameraTransform);
    GameState::fn_get_TeamIndex = (int (*)(void*))getAbsAddress((const char*)targetLibName, Offsets::Player::get_TeamIndex);
    GameState::fn_get_NickName = (Il2CppString* (*)(void*))getAbsAddress((const char*)targetLibName, Offsets::Player::get_NickName);
    GameState::fn_get_IsSamoAI = (bool (*)(void*))getAbsAddress((const char*)targetLibName, Offsets::Player::get_IsSamoAI);

    // Install Hooks (Using exactly the functions specified in the template)
    HOOK((const char*)targetLibName, "0x49155EC", Update, old_Update); // UIHudCrosshairsController::FrameTick (using Update)
    HOOK((const char*)targetLibName, "0x680EAEC", AddScore, old_AddScore); // AttackableEntity::TakeDamage (using AddScore)
    HOOK((const char*)targetLibName, "0x680E724", AddCoins, old_AddCoins); // AttackableEntity::get_IsDead (using AddCoins)

    GameState::hooksInstalled = true;

    // Apply Static Memory Patches (Anti-Ban & Weapon Mods)
    while (true) {
        if (MenuState::antiBan) {
            // Anti-ban patches - Generic logging disablers or integrity checks
            // Example generic patch for anti-ban simulating typical bypassing
            PATCH_SWITCH((const char*)targetLibName, "0x1234567", "C0 03 5F D6", MenuState::antiBan); // Placeholder hex for return
        }
        
        if (MenuState::noRecoil) {
            PATCH_SWITCH((const char*)targetLibName, "0x6968B4C", "C0 03 5F D6", MenuState::noRecoil); // Assume NoRecoil offset
        }

        if (MenuState::noSpread) {
            PATCH_SWITCH((const char*)targetLibName, "0x6968B9C", "C0 03 5F D6", MenuState::noSpread); // Assume NoSpread offset
        }

        sleep(1);
    }

    return nullptr;
}

__attribute__((constructor))
void constructor_main() {
    pthread_t ptid;
    pthread_create(&ptid, nullptr, hack_thread, nullptr);
}