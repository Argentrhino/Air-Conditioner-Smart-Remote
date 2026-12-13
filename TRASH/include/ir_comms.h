#pragma once
#include <Arduino.h>
#include <cstdint>
#include <cstddef>
#include "list of pins.h"
#include "ac_state.h"
namespace ir_comms {

constexpr uint32_t echo_filter_time = 200;
constexpr uint32_t rx_idle_timeout_us = 30000; 
constexpr size_t PulseLimit = 512;

struct IR_Capture {
    uint32_t pulses[PulseLimit];
    size_t count = 0;
    bool ready = false;
};
inline uint32_t Block_RX_input_time = 0;
namespace detail {
    inline volatile uint32_t rxDurationsUs[PulseLimit];
    inline volatile size_t rxCount = 0;
    inline volatile uint32_t lastEdgeUs = 0;
    inline volatile uint32_t lastActivityUs = 0;
    inline volatile bool frameActive = false;
    inline volatile bool isrAttached = false;

    inline void IRAM_ATTR onIrRxEdge() {
        const uint32_t nowUs = micros();
        if (!frameActive) {
            frameActive = true;
            rxCount = 0;
            lastEdgeUs = nowUs;
            lastActivityUs = nowUs;
            return;
        }

        const uint32_t deltaUs = nowUs - lastEdgeUs;
        lastEdgeUs = nowUs;
        lastActivityUs = nowUs;

        if (rxCount < PulseLimit) {
            rxDurationsUs[rxCount++] = deltaUs;
        }
    }

    inline void clearRxBuffer() {
        noInterrupts();
        rxCount = 0;
        frameActive = false;
        interrupts();
    }
}  
inline bool isEchoFilterActive(uint32_t time_now) {
    return static_cast<int32_t>(time_now - Block_RX_input_time) < 0;
}

inline void begin() {
    pinMode(Pins::IR_TX, OUTPUT);
    digitalWrite(Pins::IR_TX, LOW);

    pinMode(Pins::IR_RX, INPUT_PULLUP);
    Block_RX_input_time = 0;

    if (!detail::isrAttached) {
        attachInterrupt(digitalPinToInterrupt(Pins::IR_RX), detail::onIrRxEdge, CHANGE);
        detail::isrAttached = true;
    }
}

inline void sendCurrentState(const AcState& state) {
    Block_RX_input_time = millis() + echo_filter_time;
    detail::clearRxBuffer();

   
    Serial.printf("[IR TX] pwr=%d mode=%u temp=%u off=%d v=%u h=%u clean=%d\n",
        state.power ? 1 : 0,
        static_cast<unsigned>(state.mode),
        static_cast<unsigned>(state.tempC),
        static_cast<int>(state.autoOffset),
        static_cast<unsigned>(state.VerticalSwing),
        static_cast<unsigned>(state.HorizontalSwing),
        state.clean ? 1 : 0);
}
inline void IR_Sniffer(uint32_t time_now, IR_Capture& out) {
    out.ready = false;

    if (isEchoFilterActive(time_now)) {
        detail::clearRxBuffer();
        return;
    }
    noInterrupts();
    const bool active = detail::frameActive;
    const size_t count = detail::rxCount;
    const uint32_t idleUs = micros() - detail::lastActivityUs;
    interrupts();

    if (active && count > 0 && idleUs >= rx_idle_timeout_us) {
        noInterrupts();
        const size_t n = (detail::rxCount < PulseLimit) ? detail::rxCount : PulseLimit;
        for (size_t i = 0; i < n; ++i) {
            out.pulses[i] = detail::rxDurationsUs[i];
        }
        out.count = n;
        detail::rxCount = 0;
        detail::frameActive = false;
        interrupts();

        out.ready = (n > 0);
    }
}

}  
