#include <mod/amlmod.h>
#include <mod/logger.h>
#include <plugin-sdk/game_sa/Events.h>
#include <plugin-sdk/game_sa/engine/Pad.h>
#include <plugin-sdk/renderware/imgui/imgui_impl_renderware.h>

#include "radio_wheel_ui.h"

MYMOD(net.hesta.improvedradio, Improved Radio, 0.2.0, hesta-lang)

namespace {
bool g_imguiInitialized = false;

void OnGameProcess() {
    CPad *pad = CPad::GetPad(0);
    if (pad && pad->HornJustDown())
        RadioWheelUI::OnHornPressed();
}
} // namespace

ON_MOD_LOAD() {
    logger->SetTag("Improved Radio");
    logger->Info("Initializing the original radio wheel for GTA SA Android 2.00 ARM32.");

    g_imguiInitialized = ImGui_ImplRenderWare_Init(RadioWheelUI::Draw);
    if (!g_imguiInitialized) {
        logger->Error("RenderWare ImGui initialization failed; radio wheel UI disabled.");
        return;
    }

    Events::shutdownRwEvent += RadioWheelUI::Shutdown;
    Events::gameProcessEvent += OnGameProcess;
    logger->Info("Radio wheel UI initialized.");
}

ON_MOD_UNLOAD() {
    RadioWheelUI::Shutdown();
    if (g_imguiInitialized) {
        ImGui_ImplRenderWare_Shutdown();
        g_imguiInitialized = false;
    }
    logger->Info("Radio wheel unloaded.");
}
