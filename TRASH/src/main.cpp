#include <Arduino.h>

#include "ac_state.h"
#include "ac_timer.h"
#include "remote side scheduler.h"
#include "flash_storage.h"
#include "ir_comms.h"
#include "list of pins.h"

static AcState AC_State;
static RemoteTimers AC_Timers;
static WeeklyAcScheduler AC_Scheduler;
static flash_storage::Cooldown_Save State_Save_Throttle;
static flash_storage::Cooldown_Save Sched_Save_Throttle;

static void requestStateSave(uint32_t nowMs) {
    State_Save_Throttle.mark_changed(nowMs);
}

static void applyStateChange(uint32_t nowMs) {
    requestStateSave(nowMs);
    ir_comms::sendCurrentState(AC_State);
}

static void serviceStorage(uint32_t nowMs) {
    if (State_Save_Throttle.due(nowMs)) {
        flash_storage::save(AC_State);
        State_Save_Throttle.clear();
    }
    if (Sched_Save_Throttle.due(nowMs)) {
        flash_storage::saveSchedule(AC_Scheduler);
        Sched_Save_Throttle.clear();
    }
}

static void serviceTimers(uint32_t nowMs) {
    if (AC_Timers.OnTimer.timer_done(nowMs)) {
        const bool nextPower = AC_Timers.OnTimer.PowerStatus_After;
        AC_Timers.OnTimer.cancel();
        AC_State.SetPower(nextPower, nowMs);
        applyStateChange(nowMs);
    }

    if (AC_Timers.OffTimer.timer_done(nowMs)) {
        const bool nextPower = AC_Timers.OffTimer.PowerStatus_After;
        AC_Timers.OffTimer.cancel();
        AC_State.SetPower(nextPower, nowMs);
        applyStateChange(nowMs);
    }

    if (AC_Timers.SleepTimer.timer.timer_done(nowMs)) {
        const bool nextPower = AC_Timers.SleepTimer.timer.PowerStatus_After;
        AC_Timers.SleepTimer.cancel();
        AC_State.SetPower(nextPower, nowMs);
        applyStateChange(nowMs);
    }
}

// for network time when available and this applies to the scheduler.
static void serviceScheduler(uint32_t nowMs, bool hasClock, uint8_t weekday,
                             uint8_t hour, uint8_t minute, int16_t dayKey) {
    if (!hasClock) return;

    bool targetPower = false;
    if (AC_Scheduler.checkDue(weekday, hour, minute, dayKey, targetPower)) {
        AC_State.SetPower(targetPower, nowMs);
        applyStateChange(nowMs);
    }
}

void setup() {
    Serial.begin(115200);
    delay(200);

    ir_comms::begin();
    flash_storage::load(AC_State);
    flash_storage::loadSchedule(AC_Scheduler);
}

void loop() {
    const uint32_t nowMs = millis();

    serviceTimers(nowMs);

    // network time
    static constexpr bool kHasValidClock = false;
    static constexpr uint8_t kWeekday = 0;
    static constexpr uint8_t kHour = 0;
    static constexpr uint8_t kMinute = 0;
    static constexpr int16_t kDayKey = -1;
    serviceScheduler(nowMs, kHasValidClock, kWeekday, kHour, kMinute, kDayKey);

    serviceStorage(nowMs);
}
