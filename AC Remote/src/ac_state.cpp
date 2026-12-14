#include <Arduino.h>
#include <pins.h>
#include <ac_state.h>
bool powerOn=false;
int tempC[5] = {0, 25, 18, 24, 0};
bool Allergen_Clr = false;
bool Clean_Scheduled = false;
bool Wet_Mode = true;
const char* modes[5] = {"AUTO", "COOL", "HEAT", "DRY", "FAN"};
int modeIndex = 1;
const char* fanSpeeds[5] = {"AUTO", "HI", "MED", "LO", "ULO"};
int fanIndex[5] = {0, 0, 0, 0, 0};
int Auto_OffsetC = 0;
int min_Auto_OffsetC = -6;
int max_Auto_OffsetC = 6;

const char* Swing_V[7] = {"Off", "P1", "P2", "P3", "P4", "P5", "AUTO"};
const char* Swing_H[9] = {"Off", "Max_Left", "Left", "Centre", "Right", "Max_Right", "Converge", "Diverge", "Auto"};
int Swing_VIndex[5] = {0, 0, 0, 0, 0};
int Swing_HIndex[5] = {0, 0, 0, 0, 0};
int min_tempC = 18;
int max_tempC = 30;

float Room_TempC = 24.0f;
float Room_HumidityRh = 50.0f;
int Read_IR_Demodulator() {
    return digitalRead(IR_RX_PIN);
}
ActivePowerMode PowerMode = NORMAL;
const char* PowerModeName() {
  if (PowerMode == HIGH_POWER) return "HIGH_POWER";
  if (PowerMode == ECONOMY) return "ECONOMY";
  return "NORMAL";
}
void nextMode() {
  modeIndex = (modeIndex + 1) % 5;
  if (PowerMode == HIGH_POWER) {
    PowerMode = NORMAL;
  } else if (modeIndex == 4 && PowerMode == ECONOMY) {
    PowerMode = NORMAL;
  }
  if (modeIndex == 2 || modeIndex == 4) { // heat or FAN
    Wet_Mode = false;
  } else { // auto, cool or dry
    Wet_Mode = true;
  }
}
void nextSwing_V() {
  Swing_VIndex[modeIndex] = (Swing_VIndex[modeIndex] + 1) % 7;
}

void nextSwing_H() {
  Swing_HIndex[modeIndex] = (Swing_HIndex[modeIndex] + 1) % 9;
}
void Main_Power() {
  bool wasOn = powerOn;
  powerOn = !powerOn;
  if (wasOn && !powerOn && Clean_Scheduled && Wet_Mode) {
    Serial.println("Self cleaning cycle running to dry the A/C.");
    Clean_Scheduled = false;
  }
}
void TempUp() {
  if (modeIndex == 0) {
    if (Auto_OffsetC < max_Auto_OffsetC) {
      Auto_OffsetC = Auto_OffsetC + 1;
    }
  } else if (modeIndex == 1 || modeIndex == 2 || modeIndex == 3) {
    if (tempC[modeIndex] < max_tempC) {
      tempC[modeIndex] = tempC[modeIndex] + 1;
    }
  }
    // do nothing for fan (mode 4)

}

void TempDown() {
  if (modeIndex == 0) {
    if (Auto_OffsetC > min_Auto_OffsetC) {
      Auto_OffsetC = Auto_OffsetC - 1;
    }
  } else if (modeIndex == 1 || modeIndex == 2 || modeIndex == 3) {
    if (tempC[modeIndex] > min_tempC) {
      tempC[modeIndex] = tempC[modeIndex] - 1;
    }
  }
  // do nothing for fan (mode 4)
}
void nextFanSpeed() {
  fanIndex[modeIndex] = (fanIndex[modeIndex] + 1) % 5;
}
void printState() {
  Serial.print("Power: ");
  if (powerOn) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }
  Serial.print("Mode: ");
  Serial.println(modes[modeIndex]);
  Serial.print("Temp: ");
  if (modeIndex == 0) {
    if (Auto_OffsetC > 0) Serial.print("+");
    Serial.println(Auto_OffsetC);
  } else if (modeIndex == 4) {
    Serial.println("N/A");
  } else {
    Serial.println(tempC[modeIndex]);
  }
  Serial.print("V-Swing: ");
  Serial.println(Swing_V[Swing_VIndex[modeIndex]]);
  Serial.print("H-Swing: ");
  Serial.println(Swing_H[Swing_HIndex[modeIndex]]);
}
void cyclePowerMode() {
  if (modeIndex == 4) { // Fan mode has no boost.
    PowerMode = NORMAL;
    return;
  }
  if (modeIndex == 3) { // Dry mode only has economy.
    PowerMode = (PowerMode == ECONOMY) ? NORMAL : ECONOMY;
    return;
  }
if (PowerMode == NORMAL) PowerMode = HIGH_POWER;
else if (PowerMode == HIGH_POWER) PowerMode = ECONOMY;
else PowerMode = NORMAL;
}

void toggleAllergenClear() {
  Allergen_Clr = !Allergen_Clr;
}

void toggleClean() {
  Clean_Scheduled = !Clean_Scheduled;
}
