#pragma once
#include <cstdint>

enum class AcMode : uint8_t {
    Auto = 0,
    Cool,
    Dry,
    Fan,
    Heat,
};

struct AcState{
    bool power = false;
    AcMode mode = AcMode::Auto;
    uint8_t tempC = 24;
    int8_t autoOffset = 0;
    uint8_t vSwing = 0;
    uint8_t hSwing = 0;
    bool cleanArmed = false;
    uint32_t lastUpdatedMs = 0;

    void setTemp (int targetC, uint32_t nowMs) {
        if (targetC < 18) targetC = 18;
        if (targetC > 30) targetC = 30;
        tempC=static_cast<uint8_t>(targetC);
        lastUpdatedMs=nowMs;
    }

    void setAutoOffset (int delta, uint32_t nowMs) {
        if (delta < -6) delta = -6;
        if (delta > 6) delta = 6;
        autoOffset=static_cast<int8_t>(delta);
        lastUpdatedMs=nowMs;  
    }  
    void setPower(bool on, uint32_t nowMs) {
        power=on;
        lastUpdatedMs=nowMs;
    }
    void setMode(AcMode newMode, uint32_t nowMs) {
        mode=newMode;
        lastUpdatedMs=nowMs;
    }
};


