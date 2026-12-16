#include "ir_driver.h"
#include <Arduino.h>
#include "pins.h"
#include "ac_state.h"




void initialise_IR() {
    pinMode(IR_TX_PIN, OUTPUT);
    digitalWrite(IR_TX_PIN, LOW);
    pinMode(IR_RX_PIN, INPUT);
}
int Read_IR_Demodulator() {
    return digitalRead(IR_RX_PIN);
}
AC_IR_PACKET Build_Packet() {
    AC_IR_PACKET pkt;
    pkt.power = powerOn;
    pkt.wet_mode = Wet_Mode;
    pkt.allergen_clr = Allergen_Clr;
    pkt.clean_scheduled = Clean_Scheduled;
    pkt.power_mode = PowerMode;
    pkt.mode_index = modeIndex;
    if (modeIndex == 0) {
        pkt.temp_or_offset = Auto_OffsetC;
    } else if (modeIndex == 4) {
        pkt.temp_or_offset = 0;
    } else {
        pkt.temp_or_offset = tempC[modeIndex];
    }
    pkt.fan_speed = fanIndex[modeIndex];
    pkt.swing_v = Swing_VIndex[modeIndex];
    pkt.swing_h = Swing_HIndex[modeIndex];
    return pkt;
}

void Send_Packet(const AC_IR_PACKET& pkt) {
  // TODO: Add real IR frames for my MHI SRK63ZEA-S after I get my hardware.
  Serial.print("[IR TX STUB] pwr=");
  Serial.print(pkt.power ? "ON" : "OFF");
  Serial.print(" mode=");
  Serial.print(modes[pkt.mode_index]);
  Serial.print(" tempOrOffset=");
  Serial.print(pkt.temp_or_offset);
  Serial.print(" fan=");
  Serial.print(fanSpeeds[pkt.fan_speed]);
  Serial.print(" vSwing=");
  Serial.print(Swing_V[pkt.swing_v]);
  Serial.print(" hSwing=");
  Serial.print(Swing_H[pkt.swing_h]);
  Serial.print(" wet=");
  Serial.print(pkt.wet_mode);
  Serial.print(" allergen=");
  Serial.print(pkt.allergen_clr);
  Serial.print(" clean=");
  Serial.print(pkt.clean_scheduled);
  Serial.print(" pwrMode=");
  Serial.println(PowerModeName());
}
