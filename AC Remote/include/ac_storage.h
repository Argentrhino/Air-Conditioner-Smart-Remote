#pragma once
#include <Preferences.h>
#include "ac_state.h"

namespace AcStorage {
constexpr const char* kNamespace = "ac_remote";

inline void save(const AcState& state) {
    Preferences prefs;
    if (!prefs.begin(kNamespace, false)) {
        return;
    }
    prefs.putBool("power", state.power);
    prefs.putUChar("mode", static_cast<uint8_t>(state.mode));
    prefs.putUChar("tempC", state.tempC);
    prefs.putChar("autoOff", state.autoOffset);
    prefs.putUChar("vSwing", state.vSwing);
    prefs.putUChar("hSwing", state.hSwing);
    prefs.putBool("clean", state.cleanArmed);
    prefs.end();
}
inline void load(AcState& state) {
    Preferences prefs;
    if (!prefs.begin(kNamespace, true)) {
        return;
    }
    state.power = prefs.getBool("power", state.power);
    state.mode = static_cast<AcMode>(prefs.getUChar("mode", static_cast<uint8_t>(state.mode)));
    state.tempC = prefs.getUChar("tempC", state.tempC);
    state.autoOffset = prefs.getChar("autoOff", state.autoOffset);
    state.vSwing = prefs.getUChar("vSwing", state.vSwing);
    state.hSwing = prefs.getUChar("hSwing", state.hSwing);
    state.cleanArmed = prefs.getBool("clean", state.cleanArmed);
    prefs.end();
}

}