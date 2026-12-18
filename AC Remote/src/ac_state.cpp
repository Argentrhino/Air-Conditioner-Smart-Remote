#include <Arduino.h>
#include "pins.h"
#include "ac_state.h"
bool powerOn=false;
int tempC[5] = {0, 25, 18, 24, 0};
bool Allergen_Clr = false;
bool Clean_Scheduled = false;
bool Wet_Mode = true;
const char* modes[5] = {"AUTO", "COOL", "HEAT", "DRY", "FAN"};
int Mode_ID = 1;
const char* fanSpeeds[5] = {"AUTO", "HI", "MED", "LO", "ULO"};
int FanSpeed[5] = {0, 0, 0, 0, 0};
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




ActivePowerMode PowerMode = NORMAL;
const char* PowerModeName() {
  if (PowerMode == HIGH_POWER) return "HIGH_POWER";
  if (PowerMode == ECONOMY) return "ECONOMY";
  return "NORMAL";
}
void Apply_Mode_Rules() {
  Wet_Mode = !(Mode_ID == 2 || Mode_ID == 4);
  if (Mode_ID == 4) {
    PowerMode = NORMAL;
  } else if (PowerMode == HIGH_POWER) {
    PowerMode = NORMAL;
  }
}
void Set_Mode(int New_Mode) {
  if (New_Mode < 0 || New_Mode > 4 || New_Mode == Mode_ID) return;
  Mode_ID = New_Mode;
  Apply_Mode_Rules();
}
void Set_Swing_V(int New_Index) {
  if (New_Index < 0 || New_Index >= 7) return;
  Swing_VIndex[Mode_ID] = New_Index;
}
void Set_Swing_H(int New_Index) {
  if (New_Index < 0 || New_Index >= 9) return;
  Swing_HIndex[Mode_ID] = New_Index;
}
void Set_FanSpeed(int New_Speed){
  if (New_Speed < 0 || New_Speed >= 5) return;
  FanSpeed[Mode_ID] = New_Speed;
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
  if (Mode_ID == 0) {
    if (Auto_OffsetC < max_Auto_OffsetC) {
      Auto_OffsetC = Auto_OffsetC + 1;
    }
  } else if (Mode_ID == 1 || Mode_ID == 2 || Mode_ID == 3) {
    if (tempC[Mode_ID] < max_tempC) {
      tempC[Mode_ID] = tempC[Mode_ID] + 1;
    }
  }
    // do nothing for fan (mode 4)

}
void TempDown() {
  if (Mode_ID == 0) {
    if (Auto_OffsetC > min_Auto_OffsetC) {
      Auto_OffsetC = Auto_OffsetC - 1;
    }
  } else if (Mode_ID == 1 || Mode_ID == 2 || Mode_ID == 3) {
    if (tempC[Mode_ID] > min_tempC) {
      tempC[Mode_ID] = tempC[Mode_ID] - 1;
    }
  }
  // do nothing for fan (mode 4)
}

void printState() {
  Serial.print("Power: ");
  if (powerOn) {
    Serial.println("ON");
  } else {
    Serial.println("OFF");
  }
  Serial.print("Mode: ");
  Serial.println(modes[Mode_ID]);
  Serial.print("Temp: ");
  if (Mode_ID == 0) {
    if (Auto_OffsetC > 0) Serial.print("+");
    Serial.println(Auto_OffsetC);
  } else if (Mode_ID == 4) {
    Serial.println("N/A");
  } else {
    Serial.println(tempC[Mode_ID]);
  }
  Serial.print("V-Swing: ");
  Serial.println(Swing_V[Swing_VIndex[Mode_ID]]);
  Serial.print("H-Swing: ");
  Serial.println(Swing_H[Swing_HIndex[Mode_ID]]);
}





void cyclePowerMode() {
  if (Mode_ID == 4) { // Fan mode has no boost.
    PowerMode = NORMAL;
    return;
  }
  if (Mode_ID == 3) { // Dry mode only has economy.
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
