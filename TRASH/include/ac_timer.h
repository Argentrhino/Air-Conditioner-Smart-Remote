#pragma once
#include <cstdint>
struct OnOff_Timer {
  bool active = false;
  uint32_t start_time = 0;
  uint32_t timer_length = 0;
  bool PowerStatus_After = false;
  void activate(uint32_t nowMs, uint32_t delayMs, bool powerOnAfter) {
    active = (delayMs > 0);
    start_time = nowMs;
    timer_length = delayMs;
    PowerStatus_After = powerOnAfter;
  }
  void cancel() {
    active = false;
    timer_length = 0;
  }

  bool timer_done(uint32_t nowMs) const {
    if (!active) return false;
    return static_cast<uint32_t>(nowMs - start_time) >= timer_length;
  }
};
struct SleepTimer {
  uint8_t hours = 0;  // 0 is off and it goes from 1-10h
  OnOff_Timer timer;

  static constexpr int Min_Hrs = 0;
  static constexpr int Max_Hrs = 10;
  static constexpr int sleep_timer_range = Max_Hrs - Min_Hrs + 1;

  uint8_t setHours(uint32_t nowMs, uint8_t newHours) {
    if (newHours > static_cast<uint8_t>(Max_Hrs)) {
      newHours = 0;
    }
    hours = newHours;
    if (hours == 0) {
      timer.cancel();
    } else {
      const uint32_t ms = static_cast<uint32_t>(hours) * 3600000UL;
      timer.activate(nowMs, ms, false); 
    }
    return hours;
  }

  uint8_t stepHours(uint32_t nowMs, int sleep_set_time) {
    int pos = static_cast<int>(hours) + sleep_set_time;
    int wrapped = ((pos - Min_Hrs) % sleep_timer_range + sleep_timer_range) % sleep_timer_range + Min_Hrs;
    return setHours(nowMs, static_cast<uint8_t>(wrapped));
  }

  uint8_t stepUp(uint32_t nowMs) {
    return stepHours(nowMs, +1);
  }

  uint8_t stepDown(uint32_t nowMs) {
    return stepHours(nowMs, -1);
  }

  void cancel() {
    hours = 0;
    timer.cancel();
  }
};

struct RemoteTimers {
  OnOff_Timer OnTimer;
  OnOff_Timer OffTimer;
  SleepTimer SleepTimer;

  void setOffInMinutes(uint32_t nowMs, uint16_t minutes) {
    if (minutes == 0) {
      OffTimer.cancel();
    } else {
      OffTimer.activate(nowMs, static_cast<uint32_t>(minutes) * 60000UL, false);
    }
  }

  void setOnInMinutes(uint32_t nowMs, uint16_t minutes) {
    if (minutes == 0) {
      OnTimer.cancel();
    } else {
      OnTimer.activate(nowMs, static_cast<uint32_t>(minutes) * 60000UL, true);
    }
  }
};


