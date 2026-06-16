# BlazeXiters — Full Working Mod Menu Implementation

Transform the current template-based mod menu into a fully functional panel with real il2cpp hooks, ESP rendering, aimbot, and all features using OB53 64-bit offsets.

## Current State Analysis

The project is based on the **LGLTeam Android Mod Menu** template. Currently:
- **ImGui hook** is set up via `eglSwapBuffers` — ✅ already working
- **Menu UI** is fully designed with tabs (Aimbot, ESP, Brutal, Info) — ✅ already polished
- **`Main.cpp`** still contains template example hooks (AddScore, AddCoins, Kill, Update) — ❌ not connected to the game
- **No real game hooks** — all the functions in `Main.cpp` are generic examples, not connected to OB53 offsets
- **No ESP rendering** — the ESP tab toggles exist but nothing draws on screen
- **No aimbot logic** — toggle exists but no targeting code
- **Touch input forwarding** works via `nativeTouchEvent` JNI — ✅ already working

---

## User Review Required

> [!IMPORTANT]
> **Architecture**: This plan targets **ARM64 (arm64-v8a)** only using the OB53 64-bit offsets. ARMv7 stubs will return early (`ret`) to avoid crashes on 32-bit devices.

> [!WARNING]
> **Offsets are version-locked**: All offsets are from the **OB53 64-bit dump**. If the game updates, offsets will break and need updating.

> [!IMPORTANT]
> **OpenGL Surface View**: The current architecture hooks `eglSwapBuffers` for ImGui rendering. This plan creates a dedicated `SurfaceView` overlay on the Java side that forwards touch events to ImGui, while ImGui renders via the existing eglSwapBuffers hook on the game's own GL context. This is the standard approach for il2cpp mod menus.

---

## Open Questions

> [!IMPORTANT]
> **Q1**: The Java-side `Menu.java` has the legacy floating window menu system (LGL template). Since we're using ImGui exclusively now, should I **remove the old Java-side floating menu** entirely and only keep the overlay service + touch forwarding? I recommend yes — keeping both creates confusion.

> [!IMPORTANT]
> **Q2**: For ESP drawing — ImGui's `GetBackgroundDrawList()` will be used to draw directly on the game's framebuffer (lines, boxes, text). This is the standard approach. Confirm this is acceptable.

---

## Proposed Changes

### Component 1: Game Hooking Engine (`Main.cpp`)

Replace all template example hooks with real OB53 il2cpp hooks.

---

#### [NEW] [Offsets.h](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/Offsets.h)

Central header containing all OB53 offsets organized by category:

```cpp
// All offsets from Offsets.md organized as constexpr
namespace Offsets {
    // Player class methods
    constexpr uintptr_t Player_get_NickName = 0x684C3A0;
    constexpr uintptr_t Player_get_IsDead = 0x680E724;
    constexpr uintptr_t Player_IsVisible = 0x680EB54;
    constexpr uintptr_t Player_GetAttackableCenterWS = 0x684BDE8;
    constexpr uintptr_t Player_get_TeamIndex = 0x684C254;
    constexpr uintptr_t Player_IsSameTeamWithPlayerID = 0x680E9CC;
    // ... etc for all offsets from Offsets.md
    
    // Player field offsets
    constexpr uintptr_t Field_OriginalNickName = 0x448;
    constexpr uintptr_t Field_IsClientBot = 0x450;
    constexpr uintptr_t Field_MainCameraTransform = 0x398;
    constexpr uintptr_t Field_PlayerID = 0x3B8;
    constexpr uintptr_t Field_IsDead = 0x7C;
    
    // Weapon
    constexpr uintptr_t WeaponDynamic_Spread = 0x10;
    constexpr uintptr_t WeaponDynamic_Recoil = 0x1C;
    
    // Crosshair / Drag HS
    constexpr uintptr_t Crosshair_FrameTick = 0x49155EC;
    constexpr uintptr_t Crosshair_GetTraceDirection = 0x491E424;
    
    // Fog
    constexpr uintptr_t Fog_fogEnable = 0x4D;
    constexpr uintptr_t Fog_fogStartDistance = 0x44;
    constexpr uintptr_t Fog_fogEndDistance = 0x48;
    
    // Camera
    constexpr uintptr_t Camera_SetRotationSensitivityX = 0x5073EF8;
    constexpr uintptr_t Camera_SetRotationSensitivityY = 0x5073F08;
    
    // Speed
    constexpr uintptr_t Field_moveSpeedScale = 0x20;
    
    // Guest Reset
    constexpr uintptr_t UILogin_OnBtnGuestLogin = 0x4EC4210;
    constexpr uintptr_t UILogin_GuestLogin = 0x4EC45E8;
    
    // Damage
    constexpr uintptr_t DamageInfo_ctor = 0x703A970;
    constexpr uintptr_t DamageInfo_damageValue = 0x10;
    constexpr uintptr_t DamageInfo_isHeadshot = 0x72;
    constexpr uintptr_t DamageInfo_hitPart = 0x70;
    
    // TakeDamage
    constexpr uintptr_t AttackableEntity_TakeDamage = 0x680EAEC;
}
```

---

#### [MODIFY] [Main.cpp](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/Main.cpp)

**Complete rewrite** — Remove all template example code. Replace with:

1. **Include the new `Offsets.h`**
2. **Define il2cpp type stubs** (Vector3, Il2CppString, Il2CppObject, etc.)
3. **Function pointer typedefs** for all hooked methods
4. **Hook implementations**:
   - `Player::Update()` — main game loop hook for ESP data collection + aimbot logic
   - `AttackableEntity::TakeDamage()` — for God Mode (skip damage when enabled)
   - `AttackableEntity::get_IsDead()` — for God Mode (always return false for local player)
   - Fog control hooks
   - Speed hack via `moveSpeedScale` field patching
5. **ESP data collection**: On each frame tick, iterate the player list, store positions/names/health in a thread-safe struct array
6. **Aimbot logic**: Find closest enemy to crosshair within FOV, calculate aim direction
7. **`hack_thread()`** refactored to install all real hooks after `libil2cpp.so` loads

Key hook function signatures (ARM64):
```cpp
// God Mode — TakeDamage hook
void (*orig_TakeDamage)(void* instance, void* damageInfo);
void hook_TakeDamage(void* instance, void* damageInfo) {
    if (MenuState::godMode && isLocalPlayer(instance)) return; // Skip damage
    orig_TakeDamage(instance, damageInfo);
}

// IsDead hook — always alive for local player
bool (*orig_get_IsDead)(void* instance);
bool hook_get_IsDead(void* instance) {
    if (MenuState::godMode && isLocalPlayer(instance)) return false;
    return orig_get_IsDead(instance);
}
```

---

#### [NEW] [GameStructs.h](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/GameStructs.h)

Il2cpp type definitions and helper structures:

```cpp
struct Vector3 { float x, y, z; };
struct Vector2 { float x, y; };
struct Color { float r, g, b, a; };

// Player data cached per-frame for ESP
struct CachedPlayer {
    Vector3 worldPos;
    Vector3 headPos;
    std::string name;
    int teamIndex;
    bool isDead;
    bool isVisible;
    bool isBot;
    float distance;
    bool valid;
};
```

---

### Component 2: ESP Rendering

#### [NEW] [ESP.h](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/ESP.h) / [ESP.cpp](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/ESP.cpp)

ESP overlay drawing using ImGui's `GetBackgroundDrawList()`:

- **`DrawESP()`** — called from `DrawBlazeMenu()` (or rather from the eglSwapBuffers hook before menu rendering)
- **WorldToScreen()** — using the game's camera matrix or `Camera.WorldToScreenPoint()`
- **Draw functions**:
  - `DrawLine()` — from screen bottom center to enemy
  - `DrawBox()` — 2D bounding box (cornered or rectangle style)
  - `DrawName()` — player nickname text
  - `DrawHealthBar()` — health bar under/beside box
  - `DrawDistance()` — distance in meters text
- **Team check** — skip teammates when `espTeamCheck` is enabled
- **Dead check** — skip dead players

---

### Component 3: Aimbot Engine

#### [NEW] [Aimbot.h](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/Aimbot.h) / [Aimbot.cpp](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/Aimbot.cpp)

- **`ProcessAimbot()`** — called each frame when aimbot is enabled
- **Target selection**: Find enemy closest to crosshair center within FOV cone
- **Bone targeting**: Use `HitPart` enum (Head=0, Neck=1, Chest=2) from offsets
- **Smoothness**: Interpolate aim direction over frames (lower = snappier)
- **FOV check**: Only target enemies within the configured FOV angle
- **Drag Headshot**: When enabled, force `HitPart.Head` on the crosshair controller's `m_HitHintIsHeadShot` flag

---

### Component 4: ImGui Menu Enhancement

#### [MODIFY] [ImGuiMenu.h](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/Menu/ImGuiMenu.h)

Add new state variables:
```cpp
// Weapon
inline bool noRecoil = false;
inline bool noSpread = false;

// Visibility  
inline bool espSkeleton = false;
inline int  espLinePosition = 0;  // 0=Bottom, 1=Top, 2=Center

// Runtime info (updated from hooks)
inline int  connectedPlayers = 0;
inline int  visibleEnemies = 0;
```

#### [MODIFY] [ImGuiMenu.cpp](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/Menu/ImGuiMenu.cpp)

- Add **No Recoil** and **No Spread** toggles to the Aimbot tab
- Add **ESP Line Position** selector (Bottom/Top/Center)
- Add live **player count** and **visible enemies** display to the Info tab
- Add **status indicators** showing which hooks are active
- Improve menu sizing for mobile (responsive to screen DPI)

#### [MODIFY] [ImGuiHook.cpp](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/ImGuiHook.cpp)

- Call `DrawESP()` **before** `DrawBlazeMenu()` so ESP draws behind the menu
- Add proper DPI scaling based on display density
- Improve delta time calculation using real frame timing instead of fixed 1/60

---

### Component 5: Java-Side Touch Overlay

#### [MODIFY] [Menu.java](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/java/com/android/support/Menu.java)

Add a transparent touch-intercepting overlay that forwards all touches to ImGui's native touch handler. The current `nativeTouchEvent` JNI is already defined — we just need to ensure it's called from the overlay service's touch events consistently.

#### [MODIFY] [Launcher.java](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/java/com/android/support/Launcher.java)

Ensure the overlay service creates a full-screen transparent view that intercepts touch for ImGui when the game is running.

---

### Component 6: Build System Update

#### [MODIFY] [Android.mk](file:///c:/Users/dxdev/Documents/Codings/blaze-panel/app/src/main/jni/Android.mk)

Add new source files to the build:
```makefile
LOCAL_SRC_FILES += \
    ESP.cpp \
    Aimbot.cpp
```

---

## Verification Plan

### Automated Tests
- `gradlew assembleDebug` — verify the project compiles without errors for both arm64-v8a and armeabi-v7a

### Manual Verification
- Install on an ARM64 device
- Launch with the target game
- Verify ImGui menu renders and is interactive (touch works)
- Toggle each feature and verify:
  - ESP shows names/boxes/lines/distance over enemies
  - Aimbot snaps/smooths to nearest target
  - God Mode prevents death
  - No Fog removes fog
  - Speed Hack increases movement speed
  - Guest Reset triggers guest login flow

---

## File Summary

| File | Action | Purpose |
|------|--------|---------|
| `Offsets.h` | NEW | All OB53 offsets in one header |
| `GameStructs.h` | NEW | Il2cpp type stubs, player cache struct |
| `ESP.h/cpp` | NEW | ESP drawing (lines, boxes, names, health) |
| `Aimbot.h/cpp` | NEW | Aimbot targeting engine |
| `Main.cpp` | REWRITE | Real game hooks using OB53 offsets |
| `ImGuiMenu.h` | MODIFY | New state variables (no recoil, etc.) |
| `ImGuiMenu.cpp` | MODIFY | New toggles, status display, polish |
| `ImGuiHook.cpp` | MODIFY | ESP call, DPI scaling, frame timing |
| `Menu.java` | MODIFY | Touch overlay improvements |
| `Launcher.java` | MODIFY | Overlay service touch forwarding |
| `Android.mk` | MODIFY | Add new .cpp files |
