#ifndef IMGUI_MENU_H
#define IMGUI_MENU_H

#include "imgui/imgui.h"

// ═══════════════════════════════════════════════════════════
//  BlazeXiters Menu — State & Configuration
// ═══════════════════════════════════════════════════════════

namespace MenuState {

    // ── Menu Control ──
    inline bool menuOpen = true;
    inline bool showFloatingToggle = true; // Shows the floating 'BLAZE' button when menu is hidden
    inline int  activeTab = 0;         // 0=Aimbot, 1=ESP, 2=Brutal, 3=Info
    inline float menuAlpha = 0.0f;     // For fade-in animation
    inline float tabIndicatorX = 0.0f; // For tab slide animation
    inline float uiScale = 1.0f;       // Global UI scaling factor

    // ══════════════════════════════════════════════
    //  1. AIMBOT Section
    // ══════════════════════════════════════════════
    inline bool  enableFunctions   = false;  // Master toggle
    inline bool  enableDragHeadshot = false;
    inline bool  enableAimbot      = false;
    inline float aimbotSmoothness  = 5.0f;   // 1.0 - 20.0
    inline int   aimbotBone        = 0;       // 0=Head, 1=Neck, 2=Chest
    inline float aimbotFOV         = 90.0f;   // Field of view

    // ══════════════════════════════════════════════
    //  2. ESP Section
    // ══════════════════════════════════════════════
    inline bool enableESP     = false;  // Master toggle
    inline bool espLine       = false;
    inline bool espBox        = false;
    inline int  espBoxType    = 0;      // 0=Cornered, 1=Rectangle
    inline bool espName       = false;
    inline bool espHealth     = false;
    inline bool espDistance   = false;
    inline bool espTeamCheck  = true;

    // ══════════════════════════════════════════════
    //  3. BRUTAL Section
    // ══════════════════════════════════════════════
    inline bool enableTeleport    = false;
    inline bool teleportMap       = false;
    inline bool teleportSafeZone  = false;
    inline bool teleportCustom   = false;
    inline bool resetGuest        = false;
    inline bool godMode           = false;
    inline bool noFog             = false;
    inline bool speedHack         = false;
    inline float speedMultiplier  = 1.0f;

    // ══════════════════════════════════════════════
    //  4. INFO Section
    // ══════════════════════════════════════════════
    inline const char* licenceID   = "BLZ-XXXX-XXXX-XXXX";
    inline const char* validTill   = "2026-12-31";
    inline const char* version     = "v1.0.0 — OB53";
    inline const char* developer   = "BlazeXiters Team";
    inline const char* gameVersion = "64Bit OB53";
}

// ── Menu Render Entry Point ──
void DrawBlazeMenu();
void SetupBlazeStyle();

#endif // IMGUI_MENU_H
