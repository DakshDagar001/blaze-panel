#include "ImGuiMenu.h"
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include <cmath>
#include <cstring>
#include <algorithm>

// ═══════════════════════════════════════════════════════════════════
//  BlazeXiters — Premium Dark Theme Menu for Dear ImGui
//  Custom rendering helpers, animated toggles, styled widgets
// ═══════════════════════════════════════════════════════════════════

// ── Color Palette ──
namespace Colors {
    // Core brand
    static const ImVec4 Accent       = ImVec4(0.00f, 0.75f, 1.00f, 1.00f);  // Cyan
    static const ImVec4 AccentDim    = ImVec4(0.00f, 0.45f, 0.65f, 1.00f);
    static const ImVec4 AccentGlow   = ImVec4(0.00f, 0.75f, 1.00f, 0.15f);
    static const ImVec4 Fire         = ImVec4(1.00f, 0.35f, 0.10f, 1.00f);  // Orange fire
    static const ImVec4 FireDim      = ImVec4(0.80f, 0.25f, 0.08f, 1.00f);

    // Backgrounds
    static const ImVec4 BgDark       = ImVec4(0.06f, 0.06f, 0.08f, 0.96f);
    static const ImVec4 BgPanel      = ImVec4(0.08f, 0.09f, 0.11f, 1.00f);
    static const ImVec4 BgChild      = ImVec4(0.10f, 0.11f, 0.14f, 1.00f);
    static const ImVec4 BgHeader     = ImVec4(0.04f, 0.04f, 0.06f, 1.00f);

    // Elements
    static const ImVec4 TextPrimary  = ImVec4(0.92f, 0.93f, 0.95f, 1.00f);
    static const ImVec4 TextSecondary= ImVec4(0.55f, 0.58f, 0.65f, 1.00f);
    static const ImVec4 TextDisabled = ImVec4(0.35f, 0.37f, 0.42f, 1.00f);
    static const ImVec4 Border       = ImVec4(0.15f, 0.16f, 0.20f, 1.00f);
    static const ImVec4 BorderLight  = ImVec4(0.20f, 0.22f, 0.28f, 1.00f);

    // Status
    static const ImVec4 Green        = ImVec4(0.18f, 0.80f, 0.44f, 1.00f);
    static const ImVec4 Red          = ImVec4(0.90f, 0.25f, 0.25f, 1.00f);
    static const ImVec4 Yellow       = ImVec4(1.00f, 0.78f, 0.20f, 1.00f);
}

// ═══════════════════════════════════════════════════════════
//  Helper: Lerp between colors
// ═══════════════════════════════════════════════════════════
static ImVec4 LerpColor(const ImVec4& a, const ImVec4& b, float t) {
    return ImVec4(
        a.x + (b.x - a.x) * t,
        a.y + (b.y - a.y) * t,
        a.z + (b.z - a.z) * t,
        a.w + (b.w - a.w) * t
    );
}

static float SmoothStep(float edge0, float edge1, float x) {
    float t = std::max(0.0f, std::min(1.0f, (x - edge0) / (edge1 - edge0)));
    return t * t * (3.0f - 2.0f * t);
}

// ═══════════════════════════════════════════════════════════
//  Custom Widget: Animated Toggle Switch
// ═══════════════════════════════════════════════════════════
static bool BlazeToggle(const char* label, bool* v, bool enabled = true) {
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    if (window->SkipItems) return false;

    ImGuiContext& g = *GImGui;
    const ImGuiStyle& style = g.Style;
    const ImGuiID id = window->GetID(label);

    const float height = 20.0f;
    const float width  = 38.0f;
    const float radius = height * 0.5f;

    const ImVec2 pos = window->DC.CursorPos;
    const ImRect total_bb(pos, ImVec2(pos.x + width + style.ItemInnerSpacing.x + ImGui::CalcTextSize(label).x, pos.y + height));
    const ImRect check_bb(pos, ImVec2(pos.x + width, pos.y + height));

    ImGui::ItemSize(total_bb, style.FramePadding.y);
    if (!ImGui::ItemAdd(total_bb, id)) return false;

    bool hovered, held;
    bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

    if (pressed && enabled) *v = !(*v);

    // Animation state
    float* anim_t = &g.Style.Alpha; // We'll use ID hash for animation
    static float anim_states[256] = {};
    int anim_idx = id % 256;
    float target = *v ? 1.0f : 0.0f;
    float speed = 8.0f * g.IO.DeltaTime;
    if (anim_states[anim_idx] < target) anim_states[anim_idx] = std::min(anim_states[anim_idx] + speed, target);
    if (anim_states[anim_idx] > target) anim_states[anim_idx] = std::max(anim_states[anim_idx] - speed, target);
    float t = anim_states[anim_idx];

    // Colors
    ImVec4 bgColor;
    if (!enabled) {
        bgColor = ImVec4(0.15f, 0.15f, 0.18f, 1.0f);
    } else {
        bgColor = LerpColor(ImVec4(0.20f, 0.22f, 0.28f, 1.0f), Colors::Accent, t);
    }

    ImVec4 knobColor = enabled
        ? (hovered ? ImVec4(1.0f, 1.0f, 1.0f, 1.0f) : ImVec4(0.92f, 0.93f, 0.95f, 1.0f))
        : ImVec4(0.40f, 0.42f, 0.46f, 1.0f);

    // Draw track
    ImDrawList* draw = window->DrawList;
    draw->AddRectFilled(check_bb.Min, check_bb.Max, ImGui::ColorConvertFloat4ToU32(bgColor), radius);

    // Glow when active
    if (t > 0.01f && enabled) {
        ImVec4 glow = Colors::Accent;
        glow.w = 0.12f * t;
        draw->AddRectFilled(
            ImVec2(check_bb.Min.x - 2, check_bb.Min.y - 2),
            ImVec2(check_bb.Max.x + 2, check_bb.Max.y + 2),
            ImGui::ColorConvertFloat4ToU32(glow), radius + 2);
    }

    // Draw knob
    float knob_x = check_bb.Min.x + radius + t * (width - height);
    float knob_y = check_bb.Min.y + radius;
    float knob_r = radius - 3.0f;
    draw->AddCircleFilled(ImVec2(knob_x, knob_y), knob_r, ImGui::ColorConvertFloat4ToU32(knobColor));

    // Label
    ImVec4 textCol = enabled ? Colors::TextPrimary : Colors::TextDisabled;
    ImVec2 textPos(check_bb.Max.x + style.ItemInnerSpacing.x, pos.y + (height - ImGui::CalcTextSize(label).y) * 0.5f);
    draw->AddText(textPos, ImGui::ColorConvertFloat4ToU32(textCol), label);

    return pressed && enabled;
}

// ═══════════════════════════════════════════════════════════
//  Custom Widget: Styled Slider
// ═══════════════════════════════════════════════════════════
static bool BlazeSlider(const char* label, float* v, float v_min, float v_max, bool enabled = true) {
    if (!enabled) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImGui::ColorConvertFloat4ToU32(ImVec4(0.12f, 0.13f, 0.16f, 1.0f)));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImGui::ColorConvertFloat4ToU32(ImVec4(0.25f, 0.27f, 0.32f, 1.0f)));
    } else {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextPrimary));
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImGui::ColorConvertFloat4ToU32(ImVec4(0.12f, 0.14f, 0.18f, 1.0f)));
        ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImGui::ColorConvertFloat4ToU32(Colors::Accent));
    }

    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImGui::ColorConvertFloat4ToU32(ImVec4(0.15f, 0.17f, 0.22f, 1.0f)));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImGui::ColorConvertFloat4ToU32(ImVec4(0.18f, 0.20f, 0.26f, 1.0f)));
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImGui::ColorConvertFloat4ToU32(Colors::AccentDim));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabRounding, 6.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_GrabMinSize, 14.0f);

    bool changed = ImGui::SliderFloat(label, v, v_min, v_max, "%.1f");

    ImGui::PopStyleVar(3);
    ImGui::PopStyleColor(6);

    return changed && enabled;
}

// ═══════════════════════════════════════════════════════════
//  Custom Widget: Styled Button
// ═══════════════════════════════════════════════════════════
static bool BlazeButton(const char* label, ImVec2 size = ImVec2(0, 0), bool destructive = false) {
    ImVec4 base   = destructive ? Colors::Red : Colors::Accent;
    ImVec4 dimmed = destructive ? ImVec4(0.65f, 0.18f, 0.18f, 1.0f) : Colors::AccentDim;

    ImGui::PushStyleColor(ImGuiCol_Button,        ImGui::ColorConvertFloat4ToU32(dimmed));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered,  ImGui::ColorConvertFloat4ToU32(base));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive,   ImGui::ColorConvertFloat4ToU32(LerpColor(base, ImVec4(1,1,1,1), 0.15f)));
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 8.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(16, 8));

    bool pressed = ImGui::Button(label, size);

    ImGui::PopStyleVar(2);
    ImGui::PopStyleColor(3);
    return pressed;
}

// ═══════════════════════════════════════════════════════════
//  Section Header with icon indicator
// ═══════════════════════════════════════════════════════════
static void SectionHeader(const char* text) {
    ImDrawList* draw = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();

    // Accent bar
    draw->AddRectFilled(
        ImVec2(pos.x, pos.y + 2),
        ImVec2(pos.x + 3, pos.y + 16),
        ImGui::ColorConvertFloat4ToU32(Colors::Accent),
        2.0f
    );

    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 12.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::Accent));
    ImGui::Text("%s", text);
    ImGui::PopStyleColor();
    ImGui::Spacing();
}

// ═══════════════════════════════════════════════════════════
//  Section Separator
// ═══════════════════════════════════════════════════════════
static void SectionSeparator() {
    ImGui::Spacing();
    ImDrawList* draw = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    float width = ImGui::GetContentRegionAvail().x;
    draw->AddLine(
        ImVec2(pos.x, pos.y),
        ImVec2(pos.x + width, pos.y),
        ImGui::ColorConvertFloat4ToU32(Colors::Border),
        1.0f
    );
    ImGui::Spacing();
    ImGui::Spacing();
}

// ═══════════════════════════════════════════════════════════
//  Status Badge
// ═══════════════════════════════════════════════════════════
static void StatusBadge(const char* text, bool active) {
    ImVec4 col = active ? Colors::Green : Colors::Red;
    ImVec4 bgCol = active ? ImVec4(0.18f, 0.80f, 0.44f, 0.15f) : ImVec4(0.90f, 0.25f, 0.25f, 0.15f);

    ImVec2 textSize = ImGui::CalcTextSize(text);
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImDrawList* draw = ImGui::GetWindowDrawList();

    float padX = 10.0f, padY = 4.0f;
    ImVec2 p0(pos.x, pos.y);
    ImVec2 p1(pos.x + textSize.x + padX * 2, pos.y + textSize.y + padY * 2);

    draw->AddRectFilled(p0, p1, ImGui::ColorConvertFloat4ToU32(bgCol), 6.0f);
    draw->AddRect(p0, p1, ImGui::ColorConvertFloat4ToU32(col), 6.0f, 0, 1.0f);

    ImGui::SetCursorScreenPos(ImVec2(pos.x + padX, pos.y + padY));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(col));
    ImGui::Text("%s", text);
    ImGui::PopStyleColor();

    ImGui::SetCursorScreenPos(ImVec2(pos.x, p1.y + 4.0f));
}

// ═══════════════════════════════════════════════════════════
//  Info Row (Label : Value)
// ═══════════════════════════════════════════════════════════
static void InfoRow(const char* label, const char* value, ImVec4 valueColor = Colors::TextPrimary) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("%s", label);
    ImGui::PopStyleColor();
    ImGui::SameLine(160.0f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(valueColor));
    ImGui::Text("%s", value);
    ImGui::PopStyleColor();
}


// ═══════════════════════════════════════════════════════════════════
//
//  ██████╗ ██╗      █████╗ ███████╗███████╗    ███╗   ███╗███████╗███╗   ██╗██╗   ██╗
//  ██╔══██╗██║     ██╔══██╗╚══███╔╝██╔════╝    ████╗ ████║██╔════╝████╗  ██║██║   ██║
//  ██████╔╝██║     ███████║  ███╔╝ █████╗      ██╔████╔██║█████╗  ██╔██╗ ██║██║   ██║
//  ██╔══██╗██║     ██╔══██║ ███╔╝  ██╔══╝      ██║╚██╔╝██║██╔══╝  ██║╚██╗██║██║   ██║
//  ██████╔╝███████╗██║  ██║███████╗███████╗    ██║ ╚═╝ ██║███████╗██║ ╚████║╚██████╔╝
//  ╚═════╝ ╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝    ╚═╝     ╚═╝╚══════╝╚═╝  ╚═══╝ ╚═════╝
//
// ═══════════════════════════════════════════════════════════════════


// ═══════════════════════════════════════════════════════════
//  TAB: AIMBOT
// ═══════════════════════════════════════════════════════════
static void DrawAimbotTab() {
    using namespace MenuState;

    SectionHeader("MASTER CONTROL");
    BlazeToggle("Enable Functions", &enableFunctions);
    ImGui::Spacing();

    if (enableFunctions) {
        StatusBadge("ALL SYSTEMS ACTIVE", true);
    } else {
        StatusBadge("ALL SYSTEMS OFF", false);
    }

    SectionSeparator();

    // ── Drag Headshot ──
    SectionHeader("DRAG HEADSHOT");
    BlazeToggle("Enable Drag Headshot", &enableDragHeadshot, enableFunctions);
    if (!enableFunctions) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
        ImGui::Text("  Enable master toggle first");
        ImGui::PopStyleColor();
    }

    SectionSeparator();

    // ── Aimbot ──
    SectionHeader("AIMBOT");
    BlazeToggle("Enable Aimbot", &enableAimbot, enableFunctions);

    ImGui::Spacing();

    bool aimActive = enableFunctions && enableAimbot;

    // Bone selector
    if (aimActive) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
        ImGui::Text("Target Bone");
        ImGui::PopStyleColor();
        ImGui::SameLine(160.0f);

        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImGui::ColorConvertFloat4ToU32(ImVec4(0.12f, 0.14f, 0.18f, 1.0f)));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImGui::ColorConvertFloat4ToU32(ImVec4(0.15f, 0.17f, 0.22f, 1.0f)));
        ImGui::PushStyleColor(ImGuiCol_PopupBg, ImGui::ColorConvertFloat4ToU32(Colors::BgPanel));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 6.0f);

        const char* bones[] = { "Head", "Neck", "Chest" };
        ImGui::PushItemWidth(120.0f);
        ImGui::Combo("##bone", &aimbotBone, bones, IM_ARRAYSIZE(bones));
        ImGui::PopItemWidth();

        ImGui::PopStyleVar();
        ImGui::PopStyleColor(3);
    }

    ImGui::Spacing();

    // Smoothness slider
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(
        aimActive ? Colors::TextSecondary : Colors::TextDisabled));
    ImGui::Text("Aimbot Smoothness");
    ImGui::PopStyleColor();
    BlazeSlider("##smoothness", &aimbotSmoothness, 1.0f, 20.0f, aimActive);

    ImGui::Spacing();

    // FOV slider
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(
        aimActive ? Colors::TextSecondary : Colors::TextDisabled));
    ImGui::Text("Aimbot FOV");
    ImGui::PopStyleColor();
    BlazeSlider("##fov", &aimbotFOV, 10.0f, 360.0f, aimActive);
}

// ═══════════════════════════════════════════════════════════
//  TAB: ESP
// ═══════════════════════════════════════════════════════════
static void DrawESPTab() {
    using namespace MenuState;

    SectionHeader("MASTER CONTROL");
    BlazeToggle("Enable ESP", &enableESP);

    ImGui::Spacing();
    if (enableESP) {
        StatusBadge("ESP ACTIVE", true);
    } else {
        StatusBadge("ESP INACTIVE", false);
    }

    SectionSeparator();

    // ── Visual Features ──
    SectionHeader("VISUAL FEATURES");

    BlazeToggle("ESP Line", &espLine, enableESP);
    ImGui::Spacing();

    BlazeToggle("ESP Box", &espBox, enableESP);

    // Box type selector (only when ESP Box is on)
    if (enableESP && espBox) {
        ImGui::Spacing();
        ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.0f);

        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
        ImGui::Text("Box Style");
        ImGui::PopStyleColor();
        ImGui::SameLine(160.0f);

        // Custom radio buttons with styling
        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImGui::ColorConvertFloat4ToU32(ImVec4(0.12f, 0.14f, 0.18f, 1.0f)));
        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImGui::ColorConvertFloat4ToU32(ImVec4(0.18f, 0.20f, 0.26f, 1.0f)));
        ImGui::PushStyleColor(ImGuiCol_CheckMark, ImGui::ColorConvertFloat4ToU32(Colors::Accent));

        ImGui::RadioButton("Cornered", &espBoxType, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Rectangle", &espBoxType, 1);

        ImGui::PopStyleColor(3);
    }

    SectionSeparator();

    // ── Information Overlays ──
    SectionHeader("INFORMATION OVERLAYS");

    BlazeToggle("ESP Name", &espName, enableESP);
    ImGui::Spacing();
    BlazeToggle("ESP Health Bar", &espHealth, enableESP);
    ImGui::Spacing();
    BlazeToggle("ESP Distance", &espDistance, enableESP);

    SectionSeparator();

    // ── Filters ──
    SectionHeader("FILTERS");
    BlazeToggle("Team Check", &espTeamCheck, enableESP);
    if (enableESP) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
        ImGui::Text("  Skip teammates when enabled");
        ImGui::PopStyleColor();
    }
}

// ═══════════════════════════════════════════════════════════
//  TAB: BRUTAL
// ═══════════════════════════════════════════════════════════
static void DrawBrutalTab() {
    using namespace MenuState;

    // ── Teleport ──
    SectionHeader("TELEPORT");

    BlazeToggle("Enable Teleport", &enableTeleport);
    ImGui::Spacing();
    BlazeToggle("Teleport Map", &teleportMap, enableTeleport);
    ImGui::Spacing();
    BlazeToggle("Teleport SafeZone", &teleportSafeZone, enableTeleport);
    ImGui::Spacing();
    BlazeToggle("Teleport Custom Pos", &teleportCustom, enableTeleport);

    SectionSeparator();

    // ── Exploit Features ──
    SectionHeader("EXPLOITS");

    BlazeToggle("God Mode", &godMode);
    ImGui::Spacing();
    BlazeToggle("No Fog", &noFog);
    ImGui::Spacing();
    BlazeToggle("Speed Hack", &speedHack);

    if (speedHack) {
        ImGui::Spacing();
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
        ImGui::Text("Speed Multiplier");
        ImGui::PopStyleColor();
        BlazeSlider("##speed", &speedMultiplier, 1.0f, 10.0f, speedHack);
    }

    SectionSeparator();

    // ── Account ──
    SectionHeader("ACCOUNT");

    if (BlazeButton("Reset Guest", ImVec2(ImGui::GetContentRegionAvail().x, 0), true)) {
        resetGuest = true;
    }

    ImGui::Spacing();
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::Yellow));
    ImGui::Text("! This will reset your guest account");
    ImGui::PopStyleColor();
}

// ═══════════════════════════════════════════════════════════
//  TAB: INFO
// ═══════════════════════════════════════════════════════════
static void DrawInfoTab() {
    using namespace MenuState;

    SectionHeader("LICENSE INFORMATION");

    InfoRow("Licence ID:", licenceID, Colors::Accent);
    ImGui::Spacing();
    InfoRow("Valid Till:", validTill, Colors::Green);
    ImGui::Spacing();
    InfoRow("Status:", "Active", Colors::Green);

    SectionSeparator();

    SectionHeader("APPLICATION");

    InfoRow("Version:", version, Colors::TextPrimary);
    ImGui::Spacing();
    InfoRow("Game Build:", gameVersion, Colors::TextPrimary);
    ImGui::Spacing();
    InfoRow("Architecture:", "ARM64 (64-Bit)", Colors::TextPrimary);
    ImGui::Spacing();
    InfoRow("Render API:", "OpenGL ES 3.0", Colors::TextPrimary);

    SectionSeparator();

    SectionHeader("DEVELOPER");

    InfoRow("Developer:", developer, Colors::Fire);
    ImGui::Spacing();
    InfoRow("Framework:", "Dear ImGui + Dobby", Colors::TextPrimary);
    ImGui::Spacing();
    InfoRow("Hook Method:", "eglSwapBuffers", Colors::TextPrimary);

    SectionSeparator();

    SectionHeader("ABOUT");

    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::TextWrapped(
        "BlazeXiters is an educational reverse engineering project. "
        "This tool is developed for learning purposes to understand "
        "game internals, memory manipulation, and rendering hooks. "
        "Use responsibly and only on your own games."
    );
    ImGui::PopStyleColor();

    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Global UI Scale");
    ImGui::PopStyleColor();
    BlazeSlider("##uiscale", &uiScale, 0.5f, 2.0f, true);

    ImGui::Spacing();
    ImGui::Spacing();

    // Credits card
    ImDrawList* draw = ImGui::GetWindowDrawList();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    float w = ImGui::GetContentRegionAvail().x;

    draw->AddRectFilled(
        pos, ImVec2(pos.x + w, pos.y + 50),
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.75f, 1.00f, 0.08f)),
        8.0f
    );
    draw->AddRect(
        pos, ImVec2(pos.x + w, pos.y + 50),
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.75f, 1.00f, 0.25f)),
        8.0f, 0, 1.0f
    );

    ImGui::SetCursorScreenPos(ImVec2(pos.x + 16, pos.y + 8));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::Accent));
    ImGui::Text("Made with passion by BlazeXiters Team");
    ImGui::PopStyleColor();

    ImGui::SetCursorScreenPos(ImVec2(pos.x + 16, pos.y + 28));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
    ImGui::Text("Educational Purposes Only");
    ImGui::PopStyleColor();

    ImGui::SetCursorScreenPos(ImVec2(pos.x, pos.y + 58));
}


// ═══════════════════════════════════════════════════════════
//  Setup BlazeXiters Theme
// ═══════════════════════════════════════════════════════════
void SetupBlazeStyle() {
    ImGuiStyle& style = ImGui::GetStyle();

    // Rounding
    style.WindowRounding    = 12.0f;
    style.ChildRounding     = 8.0f;
    style.FrameRounding     = 6.0f;
    style.PopupRounding     = 8.0f;
    style.ScrollbarRounding = 8.0f;
    style.GrabRounding      = 6.0f;
    style.TabRounding       = 8.0f;

    // Sizing
    style.WindowPadding     = ImVec2(0, 0);
    style.FramePadding      = ImVec2(8, 4);
    style.ItemSpacing       = ImVec2(8, 4);
    style.ItemInnerSpacing  = ImVec2(8, 4);
    style.ScrollbarSize     = 10.0f;
    style.GrabMinSize       = 10.0f;

    // Borders
    style.WindowBorderSize  = 0.0f;
    style.ChildBorderSize   = 0.0f;
    style.PopupBorderSize   = 1.0f;
    style.FrameBorderSize   = 0.0f;

    // Colors
    ImVec4* colors = style.Colors;
    colors[ImGuiCol_WindowBg]           = Colors::BgDark;
    colors[ImGuiCol_ChildBg]            = ImVec4(0, 0, 0, 0);
    colors[ImGuiCol_PopupBg]            = Colors::BgPanel;
    colors[ImGuiCol_Border]             = Colors::Border;
    colors[ImGuiCol_BorderShadow]       = ImVec4(0, 0, 0, 0);
    colors[ImGuiCol_FrameBg]            = ImVec4(0.12f, 0.14f, 0.18f, 1.0f);
    colors[ImGuiCol_FrameBgHovered]     = ImVec4(0.16f, 0.18f, 0.24f, 1.0f);
    colors[ImGuiCol_FrameBgActive]      = ImVec4(0.20f, 0.22f, 0.28f, 1.0f);
    colors[ImGuiCol_TitleBg]            = Colors::BgHeader;
    colors[ImGuiCol_TitleBgActive]      = Colors::BgHeader;
    colors[ImGuiCol_TitleBgCollapsed]   = Colors::BgHeader;
    colors[ImGuiCol_ScrollbarBg]        = ImVec4(0.05f, 0.05f, 0.07f, 0.5f);
    colors[ImGuiCol_ScrollbarGrab]      = ImVec4(0.25f, 0.27f, 0.32f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.32f, 0.38f, 1.0f);
    colors[ImGuiCol_ScrollbarGrabActive]  = Colors::AccentDim;
    colors[ImGuiCol_CheckMark]          = Colors::Accent;
    colors[ImGuiCol_SliderGrab]         = Colors::Accent;
    colors[ImGuiCol_SliderGrabActive]   = Colors::AccentDim;
    colors[ImGuiCol_Button]             = ImVec4(0.14f, 0.16f, 0.20f, 1.0f);
    colors[ImGuiCol_ButtonHovered]      = ImVec4(0.18f, 0.20f, 0.26f, 1.0f);
    colors[ImGuiCol_ButtonActive]       = ImVec4(0.22f, 0.24f, 0.30f, 1.0f);
    colors[ImGuiCol_Header]             = ImVec4(0.14f, 0.16f, 0.20f, 1.0f);
    colors[ImGuiCol_HeaderHovered]      = ImVec4(0.18f, 0.20f, 0.26f, 1.0f);
    colors[ImGuiCol_HeaderActive]       = ImVec4(0.22f, 0.24f, 0.30f, 1.0f);
    colors[ImGuiCol_Separator]          = Colors::Border;
    colors[ImGuiCol_SeparatorHovered]   = Colors::AccentDim;
    colors[ImGuiCol_SeparatorActive]    = Colors::Accent;
    colors[ImGuiCol_Tab]                = ImVec4(0.10f, 0.11f, 0.14f, 1.0f);
    colors[ImGuiCol_TabHovered]         = ImVec4(0.16f, 0.18f, 0.24f, 1.0f);
    colors[ImGuiCol_Text]               = Colors::TextPrimary;
    colors[ImGuiCol_TextDisabled]       = Colors::TextDisabled;
}


// ═══════════════════════════════════════════════════════════
//  Main Draw Function — The BlazeXiters Menu
// ═══════════════════════════════════════════════════════════
void DrawBlazeMenu() {
    using namespace MenuState;

    if (!menuOpen) return;

    // Fade-in animation
    if (menuAlpha < 1.0f) {
        menuAlpha += ImGui::GetIO().DeltaTime * 3.0f;
        if (menuAlpha > 1.0f) menuAlpha = 1.0f;
    }
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menuAlpha);

    // Get display size for responsive sizing
    ImVec2 displaySize = ImGui::GetIO().DisplaySize;
    float menuW = displaySize.x * 0.88f;
    float menuH = displaySize.y * 0.75f;

    // Clamp for large screens
    if (menuW > 520.0f) menuW = 520.0f;
    if (menuH > 720.0f) menuH = 720.0f;

    ImGui::SetNextWindowSize(ImVec2(menuW, menuH), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(
        ImVec2(displaySize.x * 0.5f, displaySize.y * 0.5f),
        ImGuiCond_FirstUseEver,
        ImVec2(0.5f, 0.5f)
    );

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse
                           | ImGuiWindowFlags_NoTitleBar
                           | ImGuiWindowFlags_NoScrollbar
                           | ImGuiWindowFlags_NoScrollWithMouse;

    ImGui::Begin("##BlazeMenu", &menuOpen, flags);
    
    // Apply global UI scale
    ImGui::SetWindowFontScale(uiScale);

    ImDrawList* draw = ImGui::GetWindowDrawList();
    ImVec2 winPos = ImGui::GetWindowPos();
    ImVec2 winSize = ImGui::GetWindowSize();

    // ════════════════════════════════════════════════
    //  HEADER BAR
    // ════════════════════════════════════════════════
    float headerH = 56.0f;

    // Header background gradient
    ImU32 gradTop = ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.12f, 0.18f, 1.0f));
    ImU32 gradBot = ImGui::ColorConvertFloat4ToU32(Colors::BgDark);
    draw->AddRectFilledMultiColor(
        winPos,
        ImVec2(winPos.x + winSize.x, winPos.y + headerH),
        gradTop, gradTop, gradBot, gradBot
    );

    // Accent line under header
    draw->AddRectFilled(
        ImVec2(winPos.x, winPos.y + headerH - 2),
        ImVec2(winPos.x + winSize.x, winPos.y + headerH),
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.75f, 1.00f, 0.5f))
    );

    // Title: "BlazeXiters"
    ImGui::SetCursorPos(ImVec2(20, 10));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::Fire));
    // Draw fire glow behind text
    ImVec2 titlePos = ImGui::GetCursorScreenPos();
    draw->AddRectFilled(
        ImVec2(titlePos.x - 4, titlePos.y - 2),
        ImVec2(titlePos.x + 165, titlePos.y + 26),
        ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.35f, 0.1f, 0.08f)),
        4.0f
    );
    ImGui::Text("BlazeXiters");
    ImGui::PopStyleColor();

    // Subtitle
    ImGui::SetCursorPos(ImVec2(20, 34));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
    ImGui::Text("Premium Mod Menu  |  OB53 x64");
    ImGui::PopStyleColor();

    // Minimize and Close buttons (top right)
    float btnY = 14.0f;
    float closeBtnX = winSize.x - 44;
    float minBtnX = closeBtnX - 32;

    ImGui::PushStyleColor(ImGuiCol_Button, (ImU32)0);
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, 0.1f)));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, 0.2f)));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    
    // Minimize / Hide button
    ImGui::SetCursorPos(ImVec2(minBtnX, btnY));
    if (ImGui::Button("-", ImVec2(28, 28))) {
        menuOpen = false;
        showFloatingToggle = true; // Show floating BLAZE button
    }
    ImGui::PopStyleColor(2); // Pop text & active
    
    // Close / Terminate button
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.3f, 0.3f, 0.3f)));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.3f, 0.3f, 0.5f)));
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::SetCursorPos(ImVec2(closeBtnX, btnY));
    if (ImGui::Button("X", ImVec2(28, 28))) {
        menuOpen = false;
        showFloatingToggle = false; // Hide completely
    }
    ImGui::PopStyleColor(5);

    // ════════════════════════════════════════════════
    //  TAB BAR
    // ════════════════════════════════════════════════
    float tabH = 42.0f;
    float tabY = headerH;

    // Tab background
    draw->AddRectFilled(
        ImVec2(winPos.x, winPos.y + tabY),
        ImVec2(winPos.x + winSize.x, winPos.y + tabY + tabH),
        ImGui::ColorConvertFloat4ToU32(Colors::BgPanel)
    );

    const char* tabNames[] = { "AIMBOT", "ESP", "BRUTAL", "INFO" };
    const char* tabIcons[] = { "[+]", "[*]", "[!]", "[i]" };
    int tabCount = 4;
    float tabWidth = winSize.x / (float)tabCount;

    for (int i = 0; i < tabCount; i++) {
        float tx = tabWidth * i;
        ImVec2 tabPos(winPos.x + tx, winPos.y + tabY);
        ImVec2 tabEnd(tabPos.x + tabWidth, tabPos.y + tabH);

        // Tab button
        ImGui::SetCursorPos(ImVec2(tx, tabY));
        char tabID[32];
        snprintf(tabID, sizeof(tabID), "##tab%d", i);

        ImGui::PushStyleColor(ImGuiCol_Button, (ImU32)0);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImGui::ColorConvertFloat4ToU32(ImVec4(1,1,1,0.05f)));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImU32)0);

        bool isActive = (activeTab == i);
        ImVec4 textCol = isActive ? Colors::Accent : Colors::TextSecondary;
        ImGui::PushStyleColor(ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(textCol));

        if (ImGui::Button(tabID, ImVec2(tabWidth, tabH))) {
            activeTab = i;
        }

        ImGui::PopStyleColor(4);

        // Draw tab label centered
        char tabLabel[64];
        snprintf(tabLabel, sizeof(tabLabel), "%s %s", tabIcons[i], tabNames[i]);
        ImVec2 textSize = ImGui::CalcTextSize(tabLabel);
        ImVec2 textPos(
            tabPos.x + (tabWidth - textSize.x) * 0.5f,
            tabPos.y + (tabH - textSize.y) * 0.5f
        );
        draw->AddText(textPos, ImGui::ColorConvertFloat4ToU32(textCol), tabLabel);

        // Active indicator line (animated)
        if (isActive) {
            float targetX = winPos.x + tx;
            float animSpeed = 12.0f * ImGui::GetIO().DeltaTime;
            tabIndicatorX += (targetX - tabIndicatorX) * animSpeed;

            draw->AddRectFilled(
                ImVec2(tabIndicatorX + 8, winPos.y + tabY + tabH - 3),
                ImVec2(tabIndicatorX + tabWidth - 8, winPos.y + tabY + tabH),
                ImGui::ColorConvertFloat4ToU32(Colors::Accent),
                2.0f
            );
        }
    }

    // Bottom separator for tabs
    draw->AddLine(
        ImVec2(winPos.x, winPos.y + tabY + tabH),
        ImVec2(winPos.x + winSize.x, winPos.y + tabY + tabH),
        ImGui::ColorConvertFloat4ToU32(Colors::Border)
    );

    // ════════════════════════════════════════════════
    //  CONTENT AREA (Scrollable)
    // ════════════════════════════════════════════════
    float contentY = headerH + tabH + 2;
    float contentH = winSize.y - contentY;

    ImGui::SetCursorPos(ImVec2(0, contentY));

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20, 16));
    ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::ColorConvertFloat4ToU32(ImVec4(0, 0, 0, 0)));

    ImGui::BeginChild("##content", ImVec2(winSize.x, contentH), false,
        ImGuiWindowFlags_NoScrollbar);

    // Scrollable inner region
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20, 16));
    ImGui::BeginChild("##scroll", ImVec2(0, 0), false);

    ImGui::Spacing();

    switch (activeTab) {
        case 0: DrawAimbotTab();  break;
        case 1: DrawESPTab();     break;
        case 2: DrawBrutalTab();  break;
        case 3: DrawInfoTab();    break;
    }

    ImGui::Spacing();
    ImGui::Spacing();

    ImGui::EndChild();
    ImGui::PopStyleVar();

    ImGui::EndChild();
    ImGui::PopStyleColor();
    ImGui::PopStyleVar();

    // ════════════════════════════════════════════════
    //  FOOTER (subtle)
    // ════════════════════════════════════════════════
    draw->AddLine(
        ImVec2(winPos.x + 12, winPos.y + winSize.y - 1),
        ImVec2(winPos.x + winSize.x - 12, winPos.y + winSize.y - 1),
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.75f, 1.00f, 0.15f))
    );

    ImGui::End();
    ImGui::PopStyleVar(); // Alpha
}
