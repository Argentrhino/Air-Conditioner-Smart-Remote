#pragma once
#include <Preferences.h>
#include <cstdint>
#include "ac_state.h"
#include "remote side scheduler.h"

namespace flash_storage {

constexpr const char* Namespace = "ac_remote";
constexpr const char* SchedNamespace = "ac_sched";

struct Cooldown_Save {
    bool unsaved = false;
    uint32_t lastChangeMs = 0;
    uint32_t debounceMs = 1500;

    void mark_changed(uint32_t nowMs) {
        unsaved = true;
        lastChangeMs = nowMs;
    }

    bool due(uint32_t nowMs) const {
        if (!unsaved) return false;
        return static_cast<uint32_t>(nowMs - lastChangeMs) >= debounceMs;
    }

    void clear() {
        unsaved = false;
    }
};

inline void save(const AcState& state) {
    Preferences prefs;
    if (!prefs.begin(Namespace, false)) {
        return;
    }
    prefs.putBool("power", state.power);
    prefs.putUChar("mode", static_cast<uint8_t>(state.mode));
    prefs.putUChar("tempC", state.tempC);
    prefs.putChar("autoOff", state.autoOffset);
    prefs.putUChar("VerticalSwing", static_cast<uint8_t>(state.VerticalSwing));
    prefs.putUChar("HorizontalSwing", static_cast<uint8_t>(state.HorizontalSwing));
    prefs.putBool("clean", state.clean);
    prefs.end();
}

inline void load(AcState& state) {
    Preferences prefs;
    if (!prefs.begin(Namespace, true)) {
        return;
    }
    state.power = prefs.getBool("power", state.power);
    state.mode = static_cast<aircon_mode>(prefs.getUChar("mode", static_cast<uint8_t>(state.mode)));
    state.tempC = prefs.getUChar("tempC", state.tempC);
    state.autoOffset = prefs.getChar("autoOff", state.autoOffset);
    state.VerticalSwing = static_cast<VerticalSwingPos>(
        prefs.getUChar("VerticalSwing", static_cast<uint8_t>(state.VerticalSwing)));
    state.HorizontalSwing = static_cast<HorizontalSwingPos>(
        prefs.getUChar("HorizontalSwing", static_cast<uint8_t>(state.HorizontalSwing)));
    state.clean = prefs.getBool("clean", state.clean);
    prefs.end();
}

inline void saveSchedule(const WeeklyAcScheduler& sched) {
    Preferences prefs;
    if (!prefs.begin(SchedNamespace, false)) {
        return;
    }
    prefs.putBytes("days", sched.days, sizeof(sched.days));
    prefs.end();
}

inline void loadSchedule(WeeklyAcScheduler& sched) {
    Preferences prefs;
    if (!prefs.begin(SchedNamespace, true)) {
        return;
    }
    if (prefs.getBytesLength("days") == sizeof(sched.days)) {
        prefs.getBytes("days", sched.days, sizeof(sched.days));
    }
    prefs.end();
}

}  
