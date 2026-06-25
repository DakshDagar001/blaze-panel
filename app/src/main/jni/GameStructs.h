#ifndef GAME_STRUCTS_H
#define GAME_STRUCTS_H

#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <mutex>
#include <cmath>

// ═══════════════════════════════════════════════════════════
//  BlazeXiters — Il2Cpp Type Definitions & Game Structures
//  For ARM64 il2cpp Unity games (OB53)
// ═══════════════════════════════════════════════════════════

// ── Il2Cpp Base Types ──
struct Il2CppObject {
    void* klass;
    void* monitor;
};

struct Il2CppString : Il2CppObject {
    int32_t length;
    uint16_t chars[1]; // variable length UTF-16 string

    // Convert to std::string (ASCII/simple conversion)
    std::string toString() {
        if (length <= 0 || length > 256) return "";
        std::string result;
        result.reserve(length);
        for (int i = 0; i < length; i++) {
            if (chars[i] < 128) {
                result += (char)chars[i];
            } else {
                result += '?';
            }
        }
        return result;
    }
};

template<typename T>
struct Il2CppArray : Il2CppObject {
    void* bounds;
    uintptr_t max_length;
    T items[1]; // variable length

    int getLength() {
        return (int)max_length;
    }

    T* getItems() {
        return items;
    }
};

template<typename T>
struct Il2CppList : Il2CppObject {
    Il2CppArray<T>* items;
    int size;

    T get(int index) {
        if (index < 0 || index >= size || items == nullptr) return T{};
        return items->items[index];
    }

    int getSize() {
        return size;
    }
};

// ── Unity Math Types ──
struct Vector2 {
    float x, y;

    Vector2() : x(0), y(0) {}
    Vector2(float x, float y) : x(x), y(y) {}

    float magnitude() const {
        return sqrtf(x * x + y * y);
    }

    Vector2 operator-(const Vector2& other) const {
        return Vector2(x - other.x, y - other.y);
    }

    Vector2 operator+(const Vector2& other) const {
        return Vector2(x + other.x, y + other.y);
    }

    Vector2 operator*(float s) const {
        return Vector2(x * s, y * s);
    }
};

struct Vector3 {
    float x, y, z;

    Vector3() : x(0), y(0), z(0) {}
    Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

    float magnitude() const {
        return sqrtf(x * x + y * y + z * z);
    }

    float distance(const Vector3& other) const {
        float dx = x - other.x;
        float dy = y - other.y;
        float dz = z - other.z;
        return sqrtf(dx * dx + dy * dy + dz * dz);
    }

    float distance2D(const Vector3& other) const {
        float dx = x - other.x;
        float dz = z - other.z;
        return sqrtf(dx * dx + dz * dz);
    }

    Vector3 normalized() const {
        float mag = magnitude();
        if (mag < 0.0001f) return Vector3(0, 0, 0);
        return Vector3(x / mag, y / mag, z / mag);
    }

    float dot(const Vector3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 operator*(float s) const {
        return Vector3(x * s, y * s, z * s);
    }

    bool isZero() const {
        return (x == 0 && y == 0 && z == 0);
    }
};

struct Quaternion {
    float x, y, z, w;

    Quaternion() : x(0), y(0), z(0), w(1) {}
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
};

struct Color {
    float r, g, b, a;

    Color() : r(1), g(1), b(1), a(1) {}
    Color(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};

struct Matrix4x4 {
    float m[4][4];

    Vector3 MultiplyPoint3x4(const Vector3& point) const {
        Vector3 result;
        result.x = m[0][0] * point.x + m[0][1] * point.y + m[0][2] * point.z + m[0][3];
        result.y = m[1][0] * point.x + m[1][1] * point.y + m[1][2] * point.z + m[1][3];
        result.z = m[2][0] * point.x + m[2][1] * point.y + m[2][2] * point.z + m[2][3];
        return result;
    }
};

struct Rect {
    float x, y, width, height;
};

// ── Player ID Struct (IHAAMHPPLMG) ──
struct PlayerID {
    uint64_t id;
    uint32_t padding;
};

// ═══════════════════════════════════════════════════════════
//  Cached Player Data (for ESP/Aimbot, thread-safe)
// ═══════════════════════════════════════════════════════════
struct CachedPlayer {
    void*       instance;       // Pointer to the Player object in il2cpp
    Vector3     worldPos;       // GetAttackableCenterWS position (body center)
    Vector3     headPos;        // Head bone position (for aimbot)
    Vector2     screenPos;      // World-to-screen converted position
    Vector2     screenHeadPos;  // Head screen position (for box top)
    Vector2     screenFootPos;  // Foot screen position (for box bottom)
    std::string name;           // Player nickname
    int         teamIndex;      // Team index for team check
    float       distance;       // Distance from local player
    float       health;         // Current HP (0-100 normalized)
    float       maxHealth;      // Max HP
    bool        isDead;         // Is dead
    bool        isVisible;      // Is visible (not behind wall)
    bool        isBot;          // Is AI bot
    bool        onScreen;       // Is on screen (WorldToScreen succeeded)
    bool        valid;          // Is this entry valid

    CachedPlayer() : instance(nullptr), teamIndex(-1), distance(0),
                     health(100), maxHealth(100), isDead(false), isVisible(false),
                     isBot(false), onScreen(false), valid(false) {}
};

// ═══════════════════════════════════════════════════════════
//  Global Game State (accessed from hooks and render thread)
// ═══════════════════════════════════════════════════════════
namespace GameState {
    constexpr int MAX_PLAYERS = 52; // Max players in BR

    inline CachedPlayer players[MAX_PLAYERS];
    inline int          playerCount = 0;
    inline void*        localPlayer = nullptr;
    inline int          localTeamIndex = -1;
    inline Vector3      localPlayerPos;
    inline Vector3      cameraPos;
    inline bool         isInGame = false;
    inline bool         hooksInstalled = false;

    // Camera matrix for WorldToScreen
    inline Matrix4x4    viewMatrix;
    inline float        screenWidth = 0;
    inline float        screenHeight = 0;

    // Thread safety
    inline std::mutex   playerMutex;

    // Aimbot target state
    inline Vector3      aimbotTargetPos;
    inline bool         hasAimbotTarget = false;
    inline void*        lastAimTargetPlayerID = nullptr;

    // Function pointers (resolved at hook time)
    inline Vector3 (*fn_GetAttackableCenterWS)(void* instance) = nullptr;
    inline bool  (*fn_get_IsDead)(void* instance) = nullptr;
    inline bool  (*fn_IsVisible)(void* instance) = nullptr;
    inline int   (*fn_get_TeamIndex)(void* instance) = nullptr;
    inline Il2CppString* (*fn_get_NickName)(void* instance) = nullptr;
    inline bool  (*fn_IsSameTeamWithPlayerID)(void* instance, void* playerID) = nullptr;
    inline bool  (*fn_get_IsSamoAI)(void* instance) = nullptr;
    inline void* (*fn_GetRuntimeMainCameraTransform)(void* instance) = nullptr;

    // Camera WorldToScreen function pointer
    // Unity's Camera.WorldToScreenPoint
    inline Vector3 (*fn_Camera_WorldToScreenPoint)(void* camera, Vector3 worldPos, int eye) = nullptr;
    inline void* mainCamera = nullptr;
}

// ── Utility: Read field at offset from il2cpp object ──
template<typename T>
inline T ReadField(void* obj, uintptr_t offset) {
    if (obj == nullptr) return T{};
    return *reinterpret_cast<T*>((uintptr_t)obj + offset);
}

template<typename T>
inline void WriteField(void* obj, uintptr_t offset, T value) {
    if (obj == nullptr) return;
    *reinterpret_cast<T*>((uintptr_t)obj + offset) = value;
}

#endif // GAME_STRUCTS_H
