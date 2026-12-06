#include <mod/amlmod.h>
#include <android/log.h>
#include "radio_wheel.h"

namespace { improved_radio::RadioWheel g_radioWheel; }

MYMOD(net.hesta.improvedradio, Improved Radio, 0.1.0, hesta-lang)

ON_MOD_LOAD() {
    __android_log_print(ANDROID_LOG_INFO, "ImprovedRadio",
                        "ARM32 module loaded; radial-selection core initialized.");
    __android_log_print(ANDROID_LOG_INFO, "ImprovedRadio",
                        "Runtime hooks remain disabled until GTA SA 2.00 interfaces are verified.");
}

ON_MOD_UNLOAD() {
    g_radioWheel.Cancel();
    g_radioWheel.Update(1000.0f);
    __android_log_print(ANDROID_LOG_INFO, "ImprovedRadio", "Transient state reset.");
}
