#pragma once
#include <cstdint>

struct TimeWindow {
  bool enabled = false;

  uint8_t on_hr = 7;
  uint8_t on_min = 0;

  bool offEnabled = false;
  uint8_t off_hr = 23;
  uint8_t off_min = 0;

  int16_t lastOnDay = -1;
  int16_t lastOffDay = -1;

  bool checkDue(uint8_t hour, uint8_t minute, int16_t dayKey,
                bool& set_pwr_status) {
    if (!enabled) return false;

    if (on_hr == hour && on_min == minute && lastOnDay != dayKey) {
      lastOnDay = dayKey;
      set_pwr_status = true;
      return true;
    }

    if (offEnabled && off_hr == hour && off_min == minute &&
        lastOffDay != dayKey) {
      lastOffDay = dayKey;
      set_pwr_status = false;
      return true;
    }

    return false;
  }
};

struct daily_schedule {
  static constexpr uint8_t kMaxIntervals = 5;
  TimeWindow intervals[kMaxIntervals];
};

struct WeeklyAcScheduler {
  daily_schedule days[7];  // 0-6 matching Sunday-Saturday

  bool checkDue(uint8_t weekday, uint8_t hour, uint8_t minute, int16_t dayKey,
                bool& set_pwr_status) {
    if (weekday > 6 || hour > 23 || minute > 59) return false;
    daily_schedule& d = days[weekday];

    for (uint8_t i = 0; i < daily_schedule::kMaxIntervals; ++i) {
      if (d.intervals[i].checkDue(hour, minute, dayKey, set_pwr_status)) {
        return true;
      }
    }
    return false;
  }
};
