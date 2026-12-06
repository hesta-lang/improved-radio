#include <mod/amlmod.h>
#include <mod/logger.h>
#include "radio_wheel.h"

namespace { improved_radio::RadioWheel g_radioWheel; }

MYMOD(net.hesta.improvedradio, Improved Radio, 0.1.0, hesta-lang)

ON_MOD_LOAD() {
    logger->SetTag("ImprovedRadio");
    logger->Info("Improved Radio ARM32 module loaded.");
    logger->Info("Gesture and radial-selection core initialized.");
    logger->Info("Runtime hooks are disabled until GTA SA 2.00 interfaces are verified.");
}

ON_MOD_UNLOAD() {
    g_radioWheel.Cancel();
    g_radioWheel.Update(1000.0f);
    logger->Info("Improved Radio unloaded; transient state reset.");
}
