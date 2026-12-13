#pragma once
#include <cstdint>
#include "flap and louvre position.h"  

enum class aircon_mode : uint8_t {
    Auto = 0,
    Cool,
    Dry,
    Fan,
    Heat
};
struct AcState {
  bool power = false;
  aircon_mode mode = aircon_mode::Cool;
  uint8_t tempC = 24;
  int8_t autoOffset = 0;
  VerticalSwingPos VerticalSwing = VerticalSwingPos::Off;
  HorizontalSwingPos HorizontalSwing = HorizontalSwingPos::Off;
  bool clean = false;
  uint32_t lastUpdatedMs = 0;

  
  
  
  
  void SetPower(bool on, uint32_t nowMs) {
    power = on;
    lastUpdatedMs = nowMs;
  }
  void SetMode(aircon_mode newMode, uint32_t nowMs) {
    if (static_cast<uint8_t>(newMode) > static_cast<uint8_t>(aircon_mode::Heat)) {
      newMode = aircon_mode::Auto;
    }
    mode = newMode;
    lastUpdatedMs = nowMs;
  }
  void Set_Temp (int targetC, uint32_t nowMs) {
    if (targetC < 18) targetC = 18;
    if (targetC > 30) targetC = 30;
    tempC = static_cast<uint8_t>(targetC);
    lastUpdatedMs = nowMs;
  }
  void Set_AutoOffset(int offset, uint32_t nowMs) {
    if (offset < -6) offset = -6;
    if (offset > 6) offset = 6;
    autoOffset = static_cast<int8_t>(offset);
    lastUpdatedMs = nowMs;
  }
  void setting_VerticalSwing(uint32_t nowMs) {
    VerticalSwing = cycleVerticalSwing(VerticalSwing);
    if (VerticalSwing == VerticalSwingPos::Count) {
      VerticalSwing = VerticalSwingPos::Off;
    }
    lastUpdatedMs = nowMs;
  }
  void setting_HorizontalSwing(uint32_t nowMs) {
    HorizontalSwing = cycleHorizontalSwing(HorizontalSwing);
    if (HorizontalSwing == HorizontalSwingPos::Count) {
      HorizontalSwing = HorizontalSwingPos::Off;
    }
    lastUpdatedMs = nowMs;
  }
  void Set_Clean(bool pending, uint32_t nowMs) {
    clean = pending;
    lastUpdatedMs = nowMs;
  }
};
