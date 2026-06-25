#include "ImGuiMenu.h"
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>

// ═══════════════════════════════════════════════════════════════════
//  BlazeXiters — Premium Dark Theme Menu for Dear ImGui
//  Custom rendering helpers, animated toggles, styled widgets
// ═══════════════════════════════════════════════════════════════════

// ── Color Palette ──
namespace Colors {
// Core brand
static const ImVec4 Accent = ImVec4(0.85f, 0.05f, 0.05f, 1.00f);
static const ImVec4 AccentDim = ImVec4(0.50f, 0.05f, 0.05f, 1.00f);
static const ImVec4 AccentGlow = ImVec4(0.85f, 0.05f, 0.05f, 0.18f);
static const ImVec4 Fire = ImVec4(1.00f, 0.20f, 0.20f, 1.00f);
static const ImVec4 FireDim = ImVec4(0.82f, 0.10f, 0.10f, 1.00f);
static const ImVec4 Violet = ImVec4(0.30f, 0.30f, 0.30f, 1.00f);
static const ImVec4 Pink = ImVec4(0.90f, 0.10f, 0.10f, 1.00f);

// Backgrounds
static const ImVec4 BgDark = ImVec4(0.025f, 0.028f, 0.045f, 0.94f);
static const ImVec4 BgPanel = ImVec4(0.055f, 0.065f, 0.095f, 0.98f);
static const ImVec4 BgChild = ImVec4(0.075f, 0.090f, 0.125f, 0.86f);
static const ImVec4 BgHeader = ImVec4(0.030f, 0.034f, 0.055f, 1.00f);

// Elements
static const ImVec4 TextPrimary = ImVec4(0.94f, 0.97f, 0.99f, 1.00f);
static const ImVec4 TextSecondary = ImVec4(0.60f, 0.67f, 0.76f, 1.00f);
static const ImVec4 TextDisabled = ImVec4(0.35f, 0.37f, 0.42f, 1.00f);
static const ImVec4 Border = ImVec4(0.15f, 0.16f, 0.20f, 1.00f);
static const ImVec4 BorderLight = ImVec4(0.20f, 0.22f, 0.28f, 1.00f);

// Status
static const ImVec4 Green = ImVec4(0.18f, 0.80f, 0.44f, 1.00f);
static const ImVec4 Red = ImVec4(0.90f, 0.25f, 0.25f, 1.00f);
static const ImVec4 Yellow = ImVec4(1.00f, 0.78f, 0.20f, 1.00f);
} // namespace Colors

// ═══════════════════════════════════════════════════════════
//  Helper: Lerp between colors
// ═══════════════════════════════════════════════════════════
static ImVec4 LerpColor(const ImVec4 &a, const ImVec4 &b, float t) {
  return ImVec4(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t,
                a.z + (b.z - a.z) * t, a.w + (b.w - a.w) * t);
}

static float SmoothStep(float edge0, float edge1, float x) {
  float t = std::max(0.0f, std::min(1.0f, (x - edge0) / (edge1 - edge0)));
  return t * t * (3.0f - 2.0f * t);
}

// ═══════════════════════════════════════════════════════════
//  Custom Widget: Animated Toggle Switch
// ═══════════════════════════════════════════════════════════
static bool BlazeFeatureRow(const char *title, bool *v, bool enabled = true) {
  ImGuiWindow *window = ImGui::GetCurrentWindow();
  if (window->SkipItems)
    return false;

  ImGuiContext &g = *GImGui;
  const ImGuiStyle &style = g.Style;
  const ImGuiID id = window->GetID(title);

  float windowWidth = ImGui::GetContentRegionAvail().x;
  float rowHeight = 36.0f;

  const ImVec2 pos = window->DC.CursorPos;
  const ImRect total_bb(pos, ImVec2(pos.x + windowWidth, pos.y + rowHeight));

  ImGui::ItemSize(total_bb, style.FramePadding.y);
  if (!ImGui::ItemAdd(total_bb, id))
    return false;

  ImDrawList *draw = window->DrawList;

  // Background Box
  draw->AddRectFilled(
      total_bb.Min, total_bb.Max,
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.04f, 0.05f, 0.07f, 0.8f)), 6.0f);
  draw->AddRect(
      total_bb.Min, total_bb.Max,
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.12f, 0.14f, 0.18f, 1.0f)), 6.0f,
      0, 1.0f);

  // Text
  ImVec4 titleCol = enabled ? Colors::Fire : Colors::TextDisabled;
  ImVec2 textSize = ImGui::CalcTextSize(title);
  draw->AddText(ImVec2(pos.x + 12.0f, pos.y + (rowHeight - textSize.y) * 0.5f),
                ImGui::ColorConvertFloat4ToU32(titleCol), title);

  float rightX = pos.x + windowWidth - 12.0f;

  // Toggle Switch
  const float toggleW = 40.0f;
  const float toggleH = 20.0f;
  const float toggleRadius = toggleH * 0.5f;

  rightX -= toggleW;
  const ImRect toggle_bb(
      ImVec2(rightX, pos.y + (rowHeight - toggleH) * 0.5f),
      ImVec2(rightX + toggleW, pos.y + (rowHeight + toggleH) * 0.5f));

  bool hovered, held;
  bool pressed = ImGui::ButtonBehavior(total_bb, id, &hovered, &held);

  if (pressed && enabled)
    *v = !(*v);

  // Animation state
  static float anim_states[256] = {};
  int anim_idx = id % 256;
  float target = *v ? 1.0f : 0.0f;
  float speed = 12.0f * g.IO.DeltaTime;
  if (anim_states[anim_idx] < target)
    anim_states[anim_idx] = std::min(anim_states[anim_idx] + speed, target);
  if (anim_states[anim_idx] > target)
    anim_states[anim_idx] = std::max(anim_states[anim_idx] - speed, target);
  float t = anim_states[anim_idx];

  ImVec4 toggleBg =
      LerpColor(ImVec4(0.10f, 0.12f, 0.16f, 1.0f), Colors::Accent, t);
  draw->AddRectFilled(toggle_bb.Min, toggle_bb.Max,
                      ImGui::ColorConvertFloat4ToU32(toggleBg), toggleRadius);

  // Glow
  if (t > 0.01f && enabled) {
    ImVec4 glow = Colors::Accent;
    glow.w = 0.15f * t;
    draw->AddRectFilled(ImVec2(toggle_bb.Min.x - 2, toggle_bb.Min.y - 2),
                        ImVec2(toggle_bb.Max.x + 2, toggle_bb.Max.y + 2),
                        ImGui::ColorConvertFloat4ToU32(glow), toggleRadius + 2);
  }

  // Knob
  float knob_x = toggle_bb.Min.x + toggleRadius + t * (toggleW - toggleH);
  float knob_y = toggle_bb.Min.y + toggleRadius;
  float knob_r = toggleRadius - 2.5f;
  draw->AddCircleFilled(
      ImVec2(knob_x, knob_y), knob_r,
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.05f, 0.05f, 0.05f, 1.0f)));

  // No NONE button anymore

  ImGui::Spacing();
  return pressed && enabled;
}

// ═══════════════════════════════════════════════════════════
//  Custom Widget: Styled Slider
// ═══════════════════════════════════════════════════════════
static bool BlazeSlider(const char *label, float *v, float v_min, float v_max,
                        bool enabled = true) {
  if (!enabled) {
    ImGui::PushStyleColor(ImGuiCol_Text,
                          ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
    ImGui::PushStyleColor(
        ImGuiCol_FrameBg,
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.12f, 0.13f, 0.16f, 1.0f)));
    ImGui::PushStyleColor(
        ImGuiCol_SliderGrab,
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.25f, 0.27f, 0.32f, 1.0f)));
  } else {
    ImGui::PushStyleColor(ImGuiCol_Text,
                          ImGui::ColorConvertFloat4ToU32(Colors::TextPrimary));
    ImGui::PushStyleColor(
        ImGuiCol_FrameBg,
        ImGui::ColorConvertFloat4ToU32(ImVec4(0.12f, 0.14f, 0.18f, 1.0f)));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab,
                          ImGui::ColorConvertFloat4ToU32(Colors::Accent));
  }

  ImGui::PushStyleColor(
      ImGuiCol_FrameBgHovered,
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.15f, 0.17f, 0.22f, 1.0f)));
  ImGui::PushStyleColor(
      ImGuiCol_FrameBgActive,
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.18f, 0.20f, 0.26f, 1.0f)));
  ImGui::PushStyleColor(ImGuiCol_SliderGrabActive,
                        ImGui::ColorConvertFloat4ToU32(Colors::AccentDim));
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
static bool BlazeButton(const char *label, ImVec2 size = ImVec2(0, 0),
                        bool destructive = false) {
  ImVec4 base = destructive ? Colors::Red : Colors::Accent;
  ImVec4 dimmed =
      destructive ? ImVec4(0.65f, 0.18f, 0.18f, 1.0f) : Colors::AccentDim;

  ImGui::PushStyleColor(ImGuiCol_Button,
                        ImGui::ColorConvertFloat4ToU32(dimmed));
  ImGui::PushStyleColor(ImGuiCol_ButtonHovered,
                        ImGui::ColorConvertFloat4ToU32(base));
  ImGui::PushStyleColor(ImGuiCol_ButtonActive,
                        ImGui::ColorConvertFloat4ToU32(
                            LerpColor(base, ImVec4(1, 1, 1, 1), 0.15f)));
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
static void SectionHeader(const char *text) {
  ImDrawList *draw = ImGui::GetWindowDrawList();
  ImVec2 pos = ImGui::GetCursorScreenPos();

  // Accent bar
  draw->AddRectFilled(ImVec2(pos.x, pos.y + 2), ImVec2(pos.x + 3, pos.y + 16),
                      ImGui::ColorConvertFloat4ToU32(Colors::Accent), 2.0f);

  ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 12.0f);
  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::Accent));
  ImGui::Text("%s", text);
  ImGui::PopStyleColor();
  ImGui::Spacing();
}

// ═══════════════════════════════════════════════════════════
//  Section Separator
// ═══════════════════════════════════════════════════════════
static void SectionSeparator() {
  ImGui::Spacing();
  ImDrawList *draw = ImGui::GetWindowDrawList();
  ImVec2 pos = ImGui::GetCursorScreenPos();
  float width = ImGui::GetContentRegionAvail().x;
  draw->AddLine(ImVec2(pos.x, pos.y), ImVec2(pos.x + width, pos.y),
                ImGui::ColorConvertFloat4ToU32(Colors::Border), 1.0f);
  ImGui::Spacing();
  ImGui::Spacing();
}

// ═══════════════════════════════════════════════════════════
//  Status Badge
// ═══════════════════════════════════════════════════════════
static void StatusBadge(const char *text, bool active) {
  ImVec4 col = active ? Colors::Green : Colors::Red;
  ImVec4 bgCol = active ? ImVec4(0.18f, 0.80f, 0.44f, 0.15f)
                        : ImVec4(0.90f, 0.25f, 0.25f, 0.15f);

  ImVec2 textSize = ImGui::CalcTextSize(text);
  ImVec2 pos = ImGui::GetCursorScreenPos();
  ImDrawList *draw = ImGui::GetWindowDrawList();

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
static void InfoRow(const char *label, const char *value,
                    ImVec4 valueColor = Colors::TextPrimary) {
  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
  ImGui::Text("%s", label);
  ImGui::PopStyleColor();
  ImGui::SameLine(160.0f);
  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(valueColor));
  ImGui::Text("%s", value);
  ImGui::PopStyleColor();
}

// ═══════════════════════════════════════════════════════════════════
//
//  ██████╗ ██╗      █████╗ ███████╗███████╗    ███╗   ███╗███████╗███╗   ██╗██╗
//  ██╗ ██╔══██╗██║     ██╔══██╗╚══███╔╝██╔════╝    ████╗ ████║██╔════╝████╗
//  ██║██║   ██║ ██████╔╝██║     ███████║  ███╔╝ █████╗      ██╔████╔██║█████╗
//  ██╔██╗ ██║██║   ██║ ██╔══██╗██║     ██╔══██║ ███╔╝  ██╔══╝ ██║╚██╔╝██║██╔══╝
//  ██║╚██╗██║██║   ██║ ██████╔╝███████╗██║  ██║███████╗███████╗    ██║ ╚═╝
//  ██║███████╗██║ ╚████║╚██████╔╝ ╚═════╝ ╚══════╝╚═╝  ╚═╝╚══════╝╚══════╝ ╚═╝
//  ╚═╝╚══════╝╚═╝  ╚═══╝ ╚═════╝
//
// ═══════════════════════════════════════════════════════════════════

// ═══════════════════════════════════════════════════════════
//  TAB: AIMBOT
// ═══════════════════════════════════════════════════════════
static ImU32 ColorWithAlpha(const ImVec4 &color, float alpha) {
  ImVec4 c = color;
  c.w *= alpha;
  return ImGui::ColorConvertFloat4ToU32(c);
}

static void DrawBackgroundParticles(const ImVec2 &displaySize) {
  ImDrawList *bg = ImGui::GetBackgroundDrawList();
  float t = ImGui::GetTime();

  bg->AddRectFilledMultiColor(
      ImVec2(0, 0), displaySize,
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.015f, 0.020f, 0.040f, 0.78f)),
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.030f, 0.060f, 0.085f, 0.72f)),
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.090f, 0.030f, 0.060f, 0.58f)),
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.025f, 0.030f, 0.045f, 0.70f)));

  for (int i = 0; i < 72; ++i) {
    float seed = (float)i;
    float x = fmodf(seed * 97.37f + sinf(t * 0.23f + seed) * 34.0f +
                        t * (10.0f + fmodf(seed, 7.0f)),
                    displaySize.x + 80.0f) -
              40.0f;
    float y = fmodf(seed * 53.11f + cosf(t * 0.19f + seed * 0.7f) * 28.0f +
                        t * (7.0f + fmodf(seed, 5.0f)),
                    displaySize.y + 80.0f) -
              40.0f;
    float pulse = 0.55f + 0.45f * sinf(t * 1.8f + seed);
    float radius = 1.2f + fmodf(seed, 5.0f) * 0.55f;
    ImVec4 col =
        (i % 4 == 0)
            ? Colors::Accent
            : ((i % 4 == 1) ? Colors::Fire
                            : ((i % 4 == 2) ? Colors::Violet : Colors::Pink));
    col.w = 0.10f + 0.25f * pulse;
    bg->AddCircleFilled(ImVec2(x, y), radius,
                        ImGui::ColorConvertFloat4ToU32(col), 12);

    if (i % 6 == 0) {
      ImVec2 tail(x - 22.0f - pulse * 10.0f, y - 10.0f);
      bg->AddLine(tail, ImVec2(x, y), ColorWithAlpha(col, 0.45f), 1.2f);
    }
  }

  for (int i = 0; i < 10; ++i) {
    float y =
        fmodf(t * (22.0f + i * 2.0f) + i * 73.0f, displaySize.y + 160.0f) -
        80.0f;
    ImU32 col =
        ColorWithAlpha(i % 2 == 0 ? Colors::Accent : Colors::Fire, 0.07f);
    bg->AddLine(ImVec2(-40.0f, y),
                ImVec2(displaySize.x + 40.0f, y + displaySize.x * 0.16f), col,
                1.0f);
  }
}

static void DrawAimbotTab() {
  using namespace MenuState;

  BlazeFeatureRow("ENABLE Features", &enableFunctions, true);
  BlazeFeatureRow("ENABLE AIMBOT", &enableAimbot, enableFunctions);
  BlazeFeatureRow("DRAG HEADSHOT", &enableDragHeadshot, enableFunctions);

  if (enableFunctions && (enableAimbot || enableDragHeadshot)) {
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.0f);
    ImGui::PushStyleColor(
        ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Target Bone:");
    ImGui::SameLine();
    ImGui::RadioButton("Head", &aimbotBone, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Neck", &aimbotBone, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Chest", &aimbotBone, 2);
    ImGui::PopStyleColor();

    ImGui::Spacing();

    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.0f);
    ImGui::PushStyleColor(
        ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Aimbot FOV");
    ImGui::PopStyleColor();
    BlazeSlider("##aimfov", &aimbotFOV, 10.0f, 360.0f, true);

    ImGui::Spacing();

    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.0f);
    ImGui::PushStyleColor(
        ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Smoothness");
    ImGui::PopStyleColor();
    BlazeSlider("##aimsmooth", &aimbotSmoothness, 1.0f, 20.0f, true);

    ImGui::Spacing();

    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.0f);
    ImGui::PushStyleColor(
        ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Aim Range");
    ImGui::PopStyleColor();
    BlazeSlider("##aimrange", &aimbotRange, 10.0f, 400.0f, true);

    ImGui::Spacing();
    BlazeFeatureRow("DRAW FOV", &drawFOV, true);
  }
}

// ═══════════════════════════════════════════════════════════
//  TAB: ESP
// ═══════════════════════════════════════════════════════════
static void DrawESPTab() {
  using namespace MenuState;

  BlazeFeatureRow("ENABLE ESP", &enableESP, true);

  BlazeFeatureRow("ESP LINE", &espLine, enableESP);
  if (enableESP && espLine) {
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.0f);
    ImGui::PushStyleColor(
        ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Line Origin:");
    ImGui::SameLine();
    ImGui::RadioButton("Bottom", &espLinePosition, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Top", &espLinePosition, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Center", &espLinePosition, 2);
    ImGui::PopStyleColor();
    ImGui::Spacing();
  }

  BlazeFeatureRow("ESP BOX", &espBox, enableESP);
  if (enableESP && espBox) {
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 16.0f);
    ImGui::PushStyleColor(
        ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Box Style:");
    ImGui::SameLine();
    ImGui::RadioButton("Cornered", &espBoxType, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Rectangle", &espBoxType, 1);
    ImGui::PopStyleColor();
    ImGui::Spacing();
  }

  BlazeFeatureRow("ESP NAME", &espName, enableESP);
  BlazeFeatureRow("ESP HEALTH", &espHealth, enableESP);
  BlazeFeatureRow("ESP DISTANCE", &espDistance, enableESP);
  BlazeFeatureRow("TEAM CHECK", &espTeamCheck, enableESP);
}

// ═══════════════════════════════════════════════════════════
//  TAB: BRUTAL
// ═══════════════════════════════════════════════════════════
static void DrawBrutalTab() {
  using namespace MenuState;

  BlazeFeatureRow("ENABLE TELEPORT", &enableTeleport);
  BlazeFeatureRow("TELEPORT MAP", &teleportMap, enableTeleport);
  BlazeFeatureRow("TELEPORT SAFEZONE", &teleportSafeZone, enableTeleport);
  BlazeFeatureRow("TELEPORT CUSTOM", &teleportCustom, enableTeleport);

  BlazeFeatureRow("ANTI-BAN", &antiBan);
  BlazeFeatureRow("GOD MODE", &godMode);
  BlazeFeatureRow("NO FOG", &noFog);
  BlazeFeatureRow("SPEED HACK", &speedHack);

  if (speedHack) {
    ImGui::Spacing();
    ImGui::PushStyleColor(
        ImGuiCol_Text, ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
    ImGui::Text("Speed Multiplier");
    ImGui::PopStyleColor();
    BlazeSlider("##speed", &speedMultiplier, 1.0f, 10.0f, speedHack);
  }

  ImGui::Spacing();
  if (BlazeButton("RESET GUEST", ImVec2(ImGui::GetContentRegionAvail().x, 0),
                  true)) {
    resetGuest = true;
  }
}

// ═══════════════════════════════════════════════════════════
//  TAB: INFO / CONFG
// ═══════════════════════════════════════════════════════════
static void DrawInfoTab() {
  using namespace MenuState;

  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
  ImGui::Text("IMGUI Menu");
  ImGui::PopStyleColor();
  BlazeSlider("##uiscale", &uiScale, 0.5f, 2.0f, true);

  ImGui::Spacing();
  ImGui::Spacing();

  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
  ImGui::Text("Version:");
  ImGui::SameLine(120.0f);
  ImGui::TextColored(Colors::TextPrimary, "%s", version);

  ImGui::Text("Developer:");
  ImGui::SameLine(120.0f);
  ImGui::TextColored(Colors::Fire, "%s", developer);
  ImGui::PopStyleColor();

  ImGui::Spacing();
  ImGui::Spacing();

  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
  ImGui::Text("@CopyRight by Fynixx Tech");
  ImGui::PopStyleColor();
}

static void DrawSoftShadow(ImDrawList *draw, const ImVec2 &min,
                           const ImVec2 &max, float rounding) {
  for (int i = 0; i < 5; ++i) {
    float inset = (float)i * 5.0f;
    draw->AddRect(ImVec2(min.x - inset, min.y - inset),
                  ImVec2(max.x + inset, max.y + inset),
                  ImGui::ColorConvertFloat4ToU32(
                      ImVec4(0.0f, 0.0f, 0.0f, 0.10f - i * 0.015f)),
                  rounding + inset, 0, 2.0f);
  }
}

static void DrawMetricCard(ImDrawList *draw, const ImVec2 &pos,
                           const ImVec2 &size, const char *label,
                           const char *value, const ImVec4 &accent) {
  draw->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y),
                      ColorWithAlpha(Colors::BgChild, 0.96f), 10.0f);
  draw->AddRect(pos, ImVec2(pos.x + size.x, pos.y + size.y),
                ColorWithAlpha(accent, 0.38f), 10.0f, 0, 1.0f);
  draw->AddRectFilled(ImVec2(pos.x, pos.y),
                      ImVec2(pos.x + 4.0f, pos.y + size.y),
                      ColorWithAlpha(accent, 0.95f), 10.0f);
  draw->AddText(ImVec2(pos.x + 14.0f, pos.y + 8.0f),
                ColorWithAlpha(Colors::TextSecondary, 0.95f), label);
  draw->AddText(ImVec2(pos.x + 14.0f, pos.y + 29.0f),
                ColorWithAlpha(Colors::TextPrimary, 1.0f), value);
}

static bool SidebarButton(const char *icon, const char *label, bool active,
                          const ImVec2 &size) {
  ImGuiWindow *window = ImGui::GetCurrentWindow();
  ImVec2 pos = ImGui::GetCursorScreenPos();
  ImGui::InvisibleButton(label, size);
  bool pressed = ImGui::IsItemClicked();
  bool hovered = ImGui::IsItemHovered();

  ImDrawList *draw = window->DrawList;
  ImVec4 fill = active ? ImVec4(0.10f, 0.86f, 0.78f, 0.16f)
                       : (hovered ? ImVec4(1.0f, 1.0f, 1.0f, 0.055f)
                                  : ImVec4(0, 0, 0, 0));
  draw->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y),
                      ImGui::ColorConvertFloat4ToU32(fill), 9.0f);
  if (active) {
    draw->AddRectFilled(ImVec2(pos.x, pos.y + 8.0f),
                        ImVec2(pos.x + 4.0f, pos.y + size.y - 8.0f),
                        ColorWithAlpha(Colors::Accent, 1.0f), 3.0f);
  }

  ImU32 iconCol =
      ColorWithAlpha(active ? Colors::Accent : Colors::TextSecondary, 1.0f);
  ImU32 labelCol = ColorWithAlpha(
      active ? Colors::TextPrimary : Colors::TextSecondary, 1.0f);
  draw->AddText(ImVec2(pos.x + 15.0f, pos.y + 10.0f), iconCol, icon);
  draw->AddText(ImVec2(pos.x + 42.0f, pos.y + 10.0f), labelCol, label);
  return pressed;
}
// ═══════════════════════════════════════════════════════════
//  Setup BlazeXiters Theme
// ═══════════════════════════════════════════════════════════
void SetupBlazeStyle() {
  ImGuiStyle &style = ImGui::GetStyle();

  // Rounding
  style.WindowRounding = 18.0f;
  style.ChildRounding = 12.0f;
  style.FrameRounding = 9.0f;
  style.PopupRounding = 10.0f;
  style.ScrollbarRounding = 10.0f;
  style.GrabRounding = 8.0f;
  style.TabRounding = 10.0f;

  // Sizing
  style.WindowPadding = ImVec2(0, 0);
  style.FramePadding = ImVec2(10, 7);
  style.ItemSpacing = ImVec2(10, 8);
  style.ItemInnerSpacing = ImVec2(9, 6);
  style.ScrollbarSize = 8.0f;
  style.GrabMinSize = 12.0f;

  // Borders
  style.WindowBorderSize = 0.0f;
  style.ChildBorderSize = 0.0f;
  style.PopupBorderSize = 1.0f;
  style.FrameBorderSize = 0.0f;

  // Colors
  ImVec4 *colors = style.Colors;
  colors[ImGuiCol_WindowBg] = ImVec4(0.025f, 0.028f, 0.045f, 0.92f);
  colors[ImGuiCol_ChildBg] = ImVec4(0, 0, 0, 0);
  colors[ImGuiCol_PopupBg] = Colors::BgPanel;
  colors[ImGuiCol_Border] = Colors::Border;
  colors[ImGuiCol_BorderShadow] = ImVec4(0, 0, 0, 0);
  colors[ImGuiCol_FrameBg] = ImVec4(0.090f, 0.110f, 0.150f, 1.0f);
  colors[ImGuiCol_FrameBgHovered] = ImVec4(0.120f, 0.155f, 0.205f, 1.0f);
  colors[ImGuiCol_FrameBgActive] = ImVec4(0.160f, 0.200f, 0.260f, 1.0f);
  colors[ImGuiCol_TitleBg] = Colors::BgHeader;
  colors[ImGuiCol_TitleBgActive] = Colors::BgHeader;
  colors[ImGuiCol_TitleBgCollapsed] = Colors::BgHeader;
  colors[ImGuiCol_ScrollbarBg] = ImVec4(0.05f, 0.05f, 0.07f, 0.5f);
  colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.25f, 0.27f, 0.32f, 1.0f);
  colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.30f, 0.32f, 0.38f, 1.0f);
  colors[ImGuiCol_ScrollbarGrabActive] = Colors::AccentDim;
  colors[ImGuiCol_CheckMark] = Colors::Accent;
  colors[ImGuiCol_SliderGrab] = Colors::Accent;
  colors[ImGuiCol_SliderGrabActive] = Colors::AccentDim;
  colors[ImGuiCol_Button] = ImVec4(0.095f, 0.115f, 0.160f, 1.0f);
  colors[ImGuiCol_ButtonHovered] = ImVec4(0.130f, 0.170f, 0.220f, 1.0f);
  colors[ImGuiCol_ButtonActive] = ImVec4(0.160f, 0.220f, 0.275f, 1.0f);
  colors[ImGuiCol_Header] = ImVec4(0.14f, 0.16f, 0.20f, 1.0f);
  colors[ImGuiCol_HeaderHovered] = ImVec4(0.18f, 0.20f, 0.26f, 1.0f);
  colors[ImGuiCol_HeaderActive] = ImVec4(0.22f, 0.24f, 0.30f, 1.0f);
  colors[ImGuiCol_Separator] = Colors::Border;
  colors[ImGuiCol_SeparatorHovered] = Colors::AccentDim;
  colors[ImGuiCol_SeparatorActive] = Colors::Accent;
  colors[ImGuiCol_Tab] = ImVec4(0.10f, 0.11f, 0.14f, 1.0f);
  colors[ImGuiCol_TabHovered] = ImVec4(0.16f, 0.18f, 0.24f, 1.0f);
  colors[ImGuiCol_Text] = Colors::TextPrimary;
  colors[ImGuiCol_TextDisabled] = Colors::TextDisabled;
}

// ═══════════════════════════════════════════════════════════
//  Main Draw Function — The BlazeXiters Menu
// ═══════════════════════════════════════════════════════════
void DrawBlazeMenu() {
  using namespace MenuState;

  if (!menuOpen)
    return;

  // Fade-in animation
  if (menuAlpha < 1.0f) {
    menuAlpha += ImGui::GetIO().DeltaTime * 3.0f;
    if (menuAlpha > 1.0f)
      menuAlpha = 1.0f;
  }
  ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menuAlpha);

  // Get display size for responsive sizing
  ImVec2 displaySize = ImGui::GetIO().DisplaySize;
  float menuW = displaySize.x * 0.88f;
  float menuH = displaySize.y * 0.75f;

  // Clamp for large screens
  if (menuW > 520.0f)
    menuW = 520.0f;
  if (menuH > 720.0f)
    menuH = 720.0f;

  ImGui::SetNextWindowSize(ImVec2(menuW, menuH), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowPos(ImVec2(displaySize.x * 0.5f, displaySize.y * 0.5f),
                          ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));

  ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar |
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

  ImGui::Begin("##BlazeMenu", &menuOpen, flags);

  // Apply global UI scale
  ImGui::SetWindowFontScale(uiScale);

  ImDrawList *draw = ImGui::GetWindowDrawList();
  ImVec2 winPos = ImGui::GetWindowPos();
  ImVec2 winSize = ImGui::GetWindowSize();

  // ════════════════════════════════════════════════
  //  HEADER BAR
  // ════════════════════════════════════════════════
  float headerH = 56.0f;

  // Header background gradient
  ImU32 gradTop =
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.12f, 0.18f, 1.0f));
  ImU32 gradBot = ImGui::ColorConvertFloat4ToU32(Colors::BgDark);
  draw->AddRectFilledMultiColor(
      winPos, ImVec2(winPos.x + winSize.x, winPos.y + headerH), gradTop,
      gradTop, gradBot, gradBot);

  // Accent line under header
  draw->AddRectFilled(
      ImVec2(winPos.x, winPos.y + headerH - 2),
      ImVec2(winPos.x + winSize.x, winPos.y + headerH),
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.75f, 1.00f, 0.5f)));

  // Title: "BlazeXiters"
  ImGui::SetCursorPos(ImVec2(20, 10));
  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::Fire));
  // Draw fire glow behind text
  ImVec2 titlePos = ImGui::GetCursorScreenPos();
  draw->AddRectFilled(
      ImVec2(titlePos.x - 4, titlePos.y - 2),
      ImVec2(titlePos.x + 165, titlePos.y + 26),
      ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.35f, 0.1f, 0.08f)), 4.0f);
  ImGui::Text("BlazeXiters");
  ImGui::PopStyleColor();

  // Subtitle
  ImGui::SetCursorPos(ImVec2(20, 34));
  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));
  ImGui::Text("Premium Mod Menu  |  OB53 x64");
  ImGui::PopStyleColor();

  // Minimize and Close buttons (top right)
  float btnY = 14.0f;
  float closeBtnX = winSize.x - 44;
  float minBtnX = closeBtnX - 32;

  ImGui::PushStyleColor(ImGuiCol_Button, (ImU32)0);
  ImGui::PushStyleColor(
      ImGuiCol_ButtonHovered,
      ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, 0.1f)));
  ImGui::PushStyleColor(
      ImGuiCol_ButtonActive,
      ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 1.0f, 1.0f, 0.2f)));
  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));

  // Minimize / Hide button
  ImGui::SetCursorPos(ImVec2(minBtnX, btnY));
  if (ImGui::Button("-", ImVec2(28, 28))) {
    menuOpen = false;
    showFloatingToggle = true; // Show floating button
  }
  ImGui::PopStyleColor(2); // Pop text & active

  // Close / Terminate button
  ImGui::PushStyleColor(
      ImGuiCol_ButtonHovered,
      ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.3f, 0.3f, 0.3f)));
  ImGui::PushStyleColor(
      ImGuiCol_ButtonActive,
      ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.3f, 0.3f, 0.5f)));
  ImGui::PushStyleColor(ImGuiCol_Text,
                        ImGui::ColorConvertFloat4ToU32(Colors::TextSecondary));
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
  draw->AddRectFilled(ImVec2(winPos.x, winPos.y + tabY),
                      ImVec2(winPos.x + winSize.x, winPos.y + tabY + tabH),
                      ImGui::ColorConvertFloat4ToU32(Colors::BgPanel));

  const char *tabNames[] = {"AIMBOT", "ESP", "BRUTAL", "INFO"};
  const char *tabIcons[] = {"[+]", "[*]", "[!]", "[i]"};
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
    ImGui::PushStyleColor(
        ImGuiCol_ButtonHovered,
        ImGui::ColorConvertFloat4ToU32(ImVec4(1, 1, 1, 0.05f)));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImU32)0);

    bool isActive = (activeTab == i);
    ImVec4 textCol = isActive ? Colors::Accent : Colors::TextSecondary;
    ImGui::PushStyleColor(ImGuiCol_Text,
                          ImGui::ColorConvertFloat4ToU32(textCol));

    if (ImGui::Button(tabID, ImVec2(tabWidth, tabH))) {
      activeTab = i;
    }

    ImGui::PopStyleColor(4);

    // Draw tab label centered
    char tabLabel[64];
    snprintf(tabLabel, sizeof(tabLabel), "%s %s", tabIcons[i], tabNames[i]);
    ImVec2 textSize = ImGui::CalcTextSize(tabLabel);
    ImVec2 textPos(tabPos.x + (tabWidth - textSize.x) * 0.5f,
                   tabPos.y + (tabH - textSize.y) * 0.5f);
    draw->AddText(textPos, ImGui::ColorConvertFloat4ToU32(textCol), tabLabel);

    // Active indicator line (animated)
    if (isActive) {
      float targetX = winPos.x + tx;
      float animSpeed = 12.0f * ImGui::GetIO().DeltaTime;
      tabIndicatorX += (targetX - tabIndicatorX) * animSpeed;

      draw->AddRectFilled(
          ImVec2(tabIndicatorX + 8, winPos.y + tabY + tabH - 3),
          ImVec2(tabIndicatorX + tabWidth - 8, winPos.y + tabY + tabH),
          ImGui::ColorConvertFloat4ToU32(Colors::Accent), 2.0f);
    }
  }

  // Bottom separator for tabs
  draw->AddLine(ImVec2(winPos.x, winPos.y + tabY + tabH),
                ImVec2(winPos.x + winSize.x, winPos.y + tabY + tabH),
                ImGui::ColorConvertFloat4ToU32(Colors::Border));

  // ════════════════════════════════════════════════
  //  CONTENT AREA (Scrollable)
  // ════════════════════════════════════════════════
  float contentY = headerH + tabH + 2;
  float contentH = winSize.y - contentY;

  ImGui::SetCursorPos(ImVec2(0, contentY));

  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20, 16));
  ImGui::PushStyleColor(ImGuiCol_ChildBg,
                        ImGui::ColorConvertFloat4ToU32(ImVec4(0, 0, 0, 0)));

  ImGui::BeginChild("##content", ImVec2(winSize.x, contentH), false,
                    ImGuiWindowFlags_NoScrollbar);

  // Scrollable inner region
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(20, 16));
  ImGui::BeginChild("##scroll", ImVec2(0, 0), false);

  ImGui::Spacing();

  switch (activeTab) {
  case 0:
    DrawAimbotTab();
    break;
  case 1:
    DrawESPTab();
    break;
  case 2:
    DrawBrutalTab();
    break;
  case 3:
    DrawInfoTab();
    break;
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
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.00f, 0.75f, 1.00f, 0.15f)));

  ImGui::End();
  ImGui::PopStyleVar();
}

void DrawBlazeMenuAmazing() {
  using namespace MenuState;

  ImVec2 displaySize = ImGui::GetIO().DisplaySize;

  // Draw Aim FOV Circle on screen if enabled
  if (drawFOV) {
    ImGui::GetBackgroundDrawList()->AddCircle(
        ImVec2(displaySize.x * 0.5f, displaySize.y * 0.5f), aimbotFOV,
        ImGui::ColorConvertFloat4ToU32(Colors::Fire), 64, 1.5f);
  }

  if (!menuOpen)
    return;

  DrawBackgroundParticles(displaySize);

  // Fade-in animation
  if (menuAlpha < 1.0f) {
    menuAlpha += ImGui::GetIO().DeltaTime * 3.0f;
    if (menuAlpha > 1.0f)
      menuAlpha = 1.0f;
  }
  ImGui::PushStyleVar(ImGuiStyleVar_Alpha, menuAlpha);

  float menuW = displaySize.x * 0.92f;
  float menuH = displaySize.y * 0.82f;
  if (menuW > 520.0f)
    menuW = 520.0f;
  if (menuH > 780.0f)
    menuH = 780.0f;

  ImGui::SetNextWindowSize(ImVec2(menuW, menuH), ImGuiCond_FirstUseEver);
  ImGui::SetNextWindowPos(ImVec2(displaySize.x * 0.5f, displaySize.y * 0.5f),
                          ImGuiCond_FirstUseEver, ImVec2(0.5f, 0.5f));

  ImGuiWindowFlags flags =
      ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoTitleBar |
      ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse;

  ImGui::Begin("##BlazeMenuAmazing", &menuOpen, flags);
  ImGui::SetWindowFontScale(uiScale);

  ImDrawList *draw = ImGui::GetWindowDrawList();
  ImVec2 winPos = ImGui::GetWindowPos();
  ImVec2 winSize = ImGui::GetWindowSize();

  // ═══════════════════════════════════════════════
  //  BACKGROUND
  // ═══════════════════════════════════════════════
  DrawSoftShadow(draw, winPos,
                 ImVec2(winPos.x + winSize.x, winPos.y + winSize.y), 14.0f);
  draw->AddRectFilled(winPos,
                      ImVec2(winPos.x + winSize.x, winPos.y + winSize.y),
                      ColorWithAlpha(Colors::BgDark, 1.0f), 14.0f);
  draw->AddRectFilledMultiColor(
      winPos, ImVec2(winPos.x + winSize.x, winPos.y + winSize.y),
      ColorWithAlpha(Colors::Accent, 0.08f),
      ColorWithAlpha(ImVec4(0.05f, 0.05f, 0.08f, 1.0f), 0.12f),
      ColorWithAlpha(Colors::Fire, 0.06f),
      ColorWithAlpha(Colors::BgPanel, 0.85f));
  draw->AddRect(winPos, ImVec2(winPos.x + winSize.x, winPos.y + winSize.y),
                ColorWithAlpha(Colors::Accent, 0.30f), 14.0f, 0, 1.2f);

  // ═══════════════════════════════════════════════
  //  HEADER — Logo + Title
  // ═══════════════════════════════════════════════
  float headerH = 70.0f;

  draw->AddRectFilled(winPos, ImVec2(winPos.x + winSize.x, winPos.y + headerH),
                      ColorWithAlpha(ImVec4(0.02f, 0.025f, 0.04f, 1.0f), 0.95f),
                      14.0f, ImDrawFlags_RoundCornersTop);

  // Logo circle
  float logoX = winPos.x + 38.0f;
  float logoY = winPos.y + headerH * 0.5f;
  draw->AddCircleFilled(ImVec2(logoX, logoY), 22.0f,
                        ColorWithAlpha(Colors::Fire, 0.18f), 24);
  draw->AddCircle(ImVec2(logoX, logoY), 21.0f,
                  ColorWithAlpha(Colors::Fire, 0.75f), 24, 2.0f);
  draw->AddText(ImVec2(logoX - 9.0f, logoY - 9.0f),
                ColorWithAlpha(Colors::Fire, 1.0f), "FT");

  // Title
  float titleX = winPos.x + 70.0f;
  float titleY = winPos.y + 14.0f;
  draw->AddText(ImVec2(titleX, titleY), ColorWithAlpha(Colors::Fire, 1.0f),
                "BLAZE XITERS");
  draw->AddText(ImVec2(titleX, titleY + 24.0f),
                ColorWithAlpha(Colors::TextSecondary, 0.85f),
                "64Bit IMGUI Menu");

  // Header Drag Area
  ImGui::SetCursorPos(ImVec2(0, 0));
  ImGui::InvisibleButton("##header_drag", ImVec2(winSize.x, headerH));
  if (ImGui::IsItemActive() && ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
    winPos.x += ImGui::GetIO().MouseDelta.x;
    winPos.y += ImGui::GetIO().MouseDelta.y;
    ImGui::SetWindowPos(winPos);
  }

  // Animated accent line
  float sweep = 0.5f + 0.5f * sinf(ImGui::GetTime() * 1.4f);
  draw->AddLine(ImVec2(winPos.x + 16.0f, winPos.y + headerH - 2.0f),
                ImVec2(winPos.x + 16.0f + sweep * (winSize.x - 32.0f),
                       winPos.y + headerH - 2.0f),
                ColorWithAlpha(Colors::Accent, 0.5f), 2.0f);

  // ═══════════════════════════════════════════════
  //  TAB BAR — AIM / ESP / MISC / CONFG
  // ═══════════════════════════════════════════════
  float tabH = 42.0f;
  float tabY = headerH;

  draw->AddRectFilled(ImVec2(winPos.x, winPos.y + tabY),
                      ImVec2(winPos.x + winSize.x, winPos.y + tabY + tabH),
                      ColorWithAlpha(Colors::BgPanel, 0.95f));

  const char *tabLabels[] = {"AIM", "ESP", "MISC", "CONFG"};
  int tabCount = 4;
  float tabWidth = winSize.x / (float)tabCount;

  for (int i = 0; i < tabCount; i++) {
    float tx = tabWidth * i;
    ImVec2 tabPos(winPos.x + tx, winPos.y + tabY);
    bool isActive = (activeTab == i);

    if (isActive) {
      draw->AddRectFilled(ImVec2(tabPos.x + 4, tabPos.y + 2),
                          ImVec2(tabPos.x + tabWidth - 4, tabPos.y + tabH - 2),
                          ColorWithAlpha(Colors::Accent, 0.12f), 6.0f);
      draw->AddRect(ImVec2(tabPos.x + 4, tabPos.y + 2),
                    ImVec2(tabPos.x + tabWidth - 4, tabPos.y + tabH - 2),
                    ColorWithAlpha(Colors::Accent, 0.35f), 6.0f, 0, 1.0f);
    }

    ImGui::SetCursorPos(ImVec2(tx, tabY));
    char tabID[32];
    snprintf(tabID, sizeof(tabID), "##tab%d", i);

    ImGui::PushStyleColor(ImGuiCol_Button, (ImU32)0);
    ImGui::PushStyleColor(
        ImGuiCol_ButtonHovered,
        ImGui::ColorConvertFloat4ToU32(ImVec4(1, 1, 1, 0.05f)));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, (ImU32)0);
    ImVec4 textCol = isActive ? Colors::Fire : Colors::TextSecondary;
    ImGui::PushStyleColor(ImGuiCol_Text,
                          ImGui::ColorConvertFloat4ToU32(textCol));

    if (ImGui::Button(tabID, ImVec2(tabWidth, tabH))) {
      activeTab = i;
    }
    ImGui::PopStyleColor(4);

    ImVec2 textSize = ImGui::CalcTextSize(tabLabels[i]);
    ImVec2 textPos(tabPos.x + (tabWidth - textSize.x) * 0.5f,
                   tabPos.y + (tabH - textSize.y) * 0.5f);
    draw->AddText(textPos, ImGui::ColorConvertFloat4ToU32(textCol),
                  tabLabels[i]);

    if (isActive) {
      float targetX = winPos.x + tx;
      float animSpeed = 12.0f * ImGui::GetIO().DeltaTime;
      tabIndicatorX += (targetX - tabIndicatorX) * animSpeed;
      draw->AddRectFilled(
          ImVec2(tabIndicatorX + 8, winPos.y + tabY + tabH - 3),
          ImVec2(tabIndicatorX + tabWidth - 8, winPos.y + tabY + tabH),
          ImGui::ColorConvertFloat4ToU32(Colors::Accent), 2.0f);
    }
  }

  draw->AddLine(ImVec2(winPos.x, winPos.y + tabY + tabH),
                ImVec2(winPos.x + winSize.x, winPos.y + tabY + tabH),
                ImGui::ColorConvertFloat4ToU32(Colors::Border));

  // ═══════════════════════════════════════════════
  //  CONTENT AREA
  // ═══════════════════════════════════════════════
  float contentY = headerH + tabH + 2;
  float footerH = 52.0f;
  float contentH = winSize.y - contentY - footerH;

  ImGui::SetCursorPos(ImVec2(0, contentY));
  ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(16, 12));
  ImGui::PushStyleColor(ImGuiCol_ChildBg,
                        ImGui::ColorConvertFloat4ToU32(ImVec4(0, 0, 0, 0)));
  ImGui::BeginChild("##scroll_amazing", ImVec2(winSize.x, contentH), false);

  ImGui::Spacing();
  switch (activeTab) {
  case 0:
    DrawAimbotTab();
    break;
  case 1:
    DrawESPTab();
    break;
  case 2:
    DrawBrutalTab();
    break;
  case 3:
    DrawInfoTab();
    break;
  }
  ImGui::Spacing();
  ImGui::Spacing();

  ImGui::EndChild();
  ImGui::PopStyleColor();
  ImGui::PopStyleVar();

  // ═══════════════════════════════════════════════
  //  MINIMIZE BUTTON
  // ═══════════════════════════════════════════════
  ImGui::SetCursorPos(ImVec2(12.0f, winSize.y - footerH + 4.0f));
  ImGui::PushStyleColor(ImGuiCol_Button, ImGui::ColorConvertFloat4ToU32(ImVec4(
                                             0.85f, 0.08f, 0.08f, 1.0f)));
  ImGui::PushStyleColor(
      ImGuiCol_ButtonHovered,
      ImGui::ColorConvertFloat4ToU32(ImVec4(1.0f, 0.15f, 0.15f, 1.0f)));
  ImGui::PushStyleColor(
      ImGuiCol_ButtonActive,
      ImGui::ColorConvertFloat4ToU32(ImVec4(0.7f, 0.05f, 0.05f, 1.0f)));
  ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
  if (ImGui::Button("MINIMIZE", ImVec2(winSize.x - 24.0f, 38.0f))) {
    menuOpen = false;
    showFloatingToggle = true;
  }
  ImGui::PopStyleVar();
  ImGui::PopStyleColor(3);

  // Resize Grip (bottom right)
  draw->AddTriangleFilled(
      ImVec2(winPos.x + winSize.x - 16.0f, winPos.y + winSize.y - 4.0f),
      ImVec2(winPos.x + winSize.x - 4.0f, winPos.y + winSize.y - 4.0f),
      ImVec2(winPos.x + winSize.x - 4.0f, winPos.y + winSize.y - 16.0f),
      ImGui::ColorConvertFloat4ToU32(Colors::TextDisabled));

  ImGui::End();
  ImGui::PopStyleVar();
}
