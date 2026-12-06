#include "radio_wheel_ui.h"

#include "radio_wheel.h"

#include <plugin-sdk/game_sa/audio/AudioEngine.h>
#include <plugin-sdk/game_sa/engine/RsGlobal.h>
#include <plugin-sdk/renderware/imgui/imgui_impl_renderware.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>

namespace {
using improved_radio::RadioWheel;
using improved_radio::Vec2;

RadioWheel g_wheel;
int g_selectedStation = -1;
std::atomic<bool> g_hornToggleRequested{false};
std::atomic<std::uint64_t> g_lastHornTapMs{0};
std::atomic<bool> g_hasPreviousHornTap{false};
bool g_waitForActivationRelease = false;

constexpr int kStationCount = 13;
constexpr const char *kStationNames[kStationCount] = {
    "Playback FM", "K-Rose", "K-DST", "Bounce FM", "SF-UR",
    "Radio Los Santos", "Radio X", "CSR 103.9", "K-Jah West",
    "Master Sounds 98.3", "WCTR", "User Tracks", "Radio Off"
};

void DrawLauncher() {
    const ImGuiIO &io = ImGui::GetIO();
    const float scale = std::clamp(io.DisplaySize.y / 720.0f, 0.8f, 1.8f);
    const ImVec2 size(116.0f * scale, 44.0f * scale);
    ImGui::SetNextWindowPos(ImVec2(18.0f * scale, io.DisplaySize.y - size.y - 22.0f * scale),
                            ImGuiCond_Always);
    ImGui::SetNextWindowSize(size, ImGuiCond_Always);
    ImGui::SetNextWindowBgAlpha(0.72f);
    if (ImGui::Begin("##ImprovedRadioLauncher", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                     ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing)) {
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 9.0f * scale);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.07f, 0.08f, 0.10f, 0.92f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.18f, 0.20f, 0.23f, 0.98f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.28f, 0.30f, 0.34f, 1.0f));
        if (ImGui::Button("RADIO  /  SELECT", ImVec2(-1.0f, -1.0f))) {
            g_wheel.Open();
            g_selectedStation = -1;
        }
        ImGui::PopStyleColor(3);
        ImGui::PopStyleVar();
    }
    ImGui::End();
}

void DrawWheel() {
    ImGuiIO &io = ImGui::GetIO();
    const ImVec2 screen = io.DisplaySize;
    ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(screen, ImGuiCond_Always);
    if (!ImGui::Begin("##ImprovedRadioWheelCapture", nullptr,
                      ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                      ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoBringToFrontOnFocus |
                      ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoBackground |
                      ImGuiWindowFlags_NoNav)) {
        ImGui::End();
        return;
    }

    // A full-screen invisible item makes the touch backend route drag/release events to this wheel.
    ImGui::SetCursorScreenPos(ImVec2(0.0f, 0.0f));
    ImGui::InvisibleButton("##RadioWheelTouchCapture", screen);

    const float scale = std::clamp(screen.y / 720.0f, 0.75f, 1.65f);
    const ImVec2 center(screen.x * 0.5f, screen.y * 0.49f);
    const float outer = std::min(screen.x, screen.y) * 0.34f;
    const float inner = outer * 0.43f;
    const float progress = g_wheel.Update(io.DeltaTime * 1000.0f);
    const float eased = progress * progress * (3.0f - 2.0f * progress);
    const float radius = outer * (0.88f + 0.12f * eased);
    ImDrawList *draw = ImGui::GetForegroundDrawList();

    draw->AddRectFilled(ImVec2(0.0f, 0.0f), screen, IM_COL32(0, 0, 0, 145));
    draw->AddCircleFilled(center, radius + 8.0f * scale, IM_COL32(5, 7, 10, 220), 72);

    const float segment = 6.28318530718f / static_cast<float>(kStationCount);
    const ImVec2 pointer = io.MousePos;
    const Vec2 relative{(pointer.x - center.x) / std::max(radius, 1.0f),
                        (pointer.y - center.y) / std::max(radius, 1.0f)};
    const int hover = g_wheel.SelectStation(relative, kStationCount);
    const bool ignoreActivationTouch = g_waitForActivationRelease;
    if (g_waitForActivationRelease && !io.MouseDown[0])
        g_waitForActivationRelease = false;
    if (!ignoreActivationTouch && io.MouseDown[0])
        g_selectedStation = hover;

    for (int i = 0; i < kStationCount; ++i) {
        const float a0 = -1.57079632679f + segment * static_cast<float>(i) + 0.018f;
        const float a1 = -1.57079632679f + segment * static_cast<float>(i + 1) - 0.018f;
        const bool active = (io.MouseDown[0] && hover == i) || g_selectedStation == i;
        const ImU32 fill = active ? IM_COL32(225, 157, 55, 245) : IM_COL32(28, 34, 42, 235);
        draw->PathClear();
        draw->PathArcTo(center, radius, a0, a1, 14);
        draw->PathLineTo(ImVec2(center.x + std::cos(a1) * inner, center.y + std::sin(a1) * inner));
        draw->PathArcTo(center, inner, a1, a0, 14);
        draw->PathFillConvex(fill);
        draw->PathClear();
        draw->PathArcTo(center, radius, a0, a1, 14);
        draw->PathLineTo(ImVec2(center.x + std::cos(a1) * inner, center.y + std::sin(a1) * inner));
        draw->PathArcTo(center, inner, a1, a0, 14);
        draw->PathStroke(IM_COL32(4, 6, 8, 220), true, 2.0f * scale);

        const float mid = (a0 + a1) * 0.5f;
        const float textRadius = (radius + inner) * 0.5f;
        const ImVec2 labelCenter(center.x + std::cos(mid) * textRadius,
                                 center.y + std::sin(mid) * textRadius);
        const char *label = kStationNames[i];
        const ImVec2 textSize = ImGui::CalcTextSize(label);
        draw->AddText(ImVec2(labelCenter.x - textSize.x * 0.5f,
                             labelCenter.y - textSize.y * 0.5f),
                      IM_COL32(245, 246, 248, 255), label);
    }

    draw->AddCircleFilled(center, inner * 0.88f, IM_COL32(10, 13, 17, 245), 48);
    const char *centerText = g_selectedStation >= 0 ? kStationNames[g_selectedStation] : "RADIO";
    const ImVec2 centerTextSize = ImGui::CalcTextSize(centerText);
    draw->AddText(ImVec2(center.x - centerTextSize.x * 0.5f,
                         center.y - centerTextSize.y * 0.5f),
                  IM_COL32(250, 250, 250, 255), centerText);
    draw->AddText(ImVec2(center.x - 92.0f * scale, center.y + inner + 15.0f * scale),
                  IM_COL32(235, 238, 242, 230), "Drag to choose  |  Release to confirm");

    if (!ignoreActivationTouch && io.MouseReleased[0]) {
        if (g_selectedStation >= 0) {
            AudioEngine.RetuneRadio(static_cast<i8>(g_selectedStation));
        }
        g_wheel.Close();
        g_selectedStation = -1;
    }
    ImGui::End();
}
} // namespace

namespace RadioWheelUI {
void OnHornPressed() {
    const auto now = std::chrono::steady_clock::now().time_since_epoch();
    const auto timestamp = static_cast<std::uint64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(now).count());
    const std::uint64_t previous = g_lastHornTapMs.load(std::memory_order_relaxed);
    if (g_hasPreviousHornTap.load(std::memory_order_relaxed) && timestamp >= previous &&
        timestamp - previous <= 280u) {
        g_hasPreviousHornTap.store(false, std::memory_order_relaxed);
        g_hornToggleRequested.store(true, std::memory_order_release);
    } else {
        g_lastHornTapMs.store(timestamp, std::memory_order_relaxed);
        g_hasPreviousHornTap.store(true, std::memory_order_relaxed);
    }
}

void Draw() {
    if (g_hornToggleRequested.exchange(false, std::memory_order_acq_rel)) {
        if (g_wheel.IsVisible()) {
            g_wheel.Close();
            g_selectedStation = -1;
        } else {
            g_wheel.Open();
            g_selectedStation = -1;
        }
        g_waitForActivationRelease = true;
    }
    if (g_wheel.IsVisible()) {
        DrawWheel();
        return;
    }

    // The horn double-press is the primary trigger; this touch button is a manual fallback.
    DrawLauncher();
}

void Shutdown() {
    g_wheel.Cancel();
    g_wheel.Update(1000.0f);
    g_selectedStation = -1;
    g_hornToggleRequested.store(false, std::memory_order_release);
    g_hasPreviousHornTap.store(false, std::memory_order_relaxed);
    g_waitForActivationRelease = false;
}
} // namespace RadioWheelUI
