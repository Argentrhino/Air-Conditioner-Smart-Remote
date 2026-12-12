#pragma once
#include <Arduino.h>
#include <cstdint>
#include <cstddef>
#include "pins.h"
#include "ac_state.h"

namespace IrLink {
constexpr uint32_t kEchoGuardMs = 200;
constexpr size_t kMaxRawPulses = 512;
struct CapturedFrame {
    uint32_t pulses[kMaxRawPulses];
    size_t count = 0;
    bool ready = false;
};
inline uint32_t g_muteUntilMs = 0;
inline void begin() {
    pinMode(Pins::IR_TX, OUTPUT);
    digitalWrite(Pins::IR_TX, LOW);
    pinMode(Pins::IR_RX, INPUT_PULLUP);
    g_muteUntilMs = 0;
}
inline bool isEchoGuardActive(uint32_t nowMs) {
    return static_cast<int32_t>(nowMs - g_muteUntilMs) < 0;
}
inline void begin() {
    pinMode(Pins::IR_TX, OUTPUT);
    digitalWrite(Pins::IR_TX, LOW);
    pinMode(Pins::IR_RX, INPUT_PULLUP);
    g_muteUntilMs = 0;
}
inline bool isEchoGuardActive(uint32_t nowMs) {
    return static_cast<int32_t>(nowMs-g_muteUntilMs) < 0;
}
inline void sendCurrentState(const AcState& state) {
    g_muteUntilMs = millis() + kEchoGuardMs;
    // USB DEBUG
    Serial.printf("[IR TX] pwr=%d mode=%u temp=%u off=%d v=%u h=%u clean=%d\n",
        state.power ? 1 : 0,
        static_cast<unsigned>(state.mode),
        static_cast<unsigned>(state.tempC),
        static_cast<int>(state.autoOffset),
        static_cast<unsigned>(state.vSwing),
        static_cast<unsigned>(state.hSwing),
        state.cleanArmed ? 1 : 0);
  
}

inline void pollSniffer(uint32_t nowMs, CapturedFrame& out) {
    if (isEchoGuardActive(nowMs)) {
        out.ready = false;
        return;
    }
}
}