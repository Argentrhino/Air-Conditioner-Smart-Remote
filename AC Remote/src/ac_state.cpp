#include <Arduino.h>
#include <Preferences.h>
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

static Preferences prefs;
static bool State_Changed = false;
static unsigned long Last_Change = 0;
bool Cleaning_Active = false;



ActivePowerMode PowerMode = NORMAL;
const char* PowerModeName() {
  if (PowerMode == HIGH_POWER) return "HIGH_POWER";
  if (PowerMode == ECONOMY) return "ECONOMY";
  return "NORMAL";
}
void Apply_Mode_Rules() {
  Wet_Mode = (Mode_ID == 0 || Mode_ID == 1 || Mode_ID == 3);
  if (Mode_ID == 4) {
    PowerMode = NORMAL;
  } else if (Mode_ID == 3 && PowerMode == HIGH_POWER) {
    PowerMode = NORMAL;
  }
}
void Set_Mode(int New_Mode) {
  if (New_Mode < 0 || New_Mode > 4 || New_Mode == Mode_ID) return;
  Mode_ID = New_Mode;
  Apply_Mode_Rules();
  Mark_State_Changed();
}
void Set_Swing_V(int New_Index) {
  if (New_Index < 0 || New_Index >= 7) return;
  Swing_VIndex[Mode_ID] = New_Index;
  Mark_State_Changed();
}
void Set_Swing_H(int New_Index) {
  if (New_Index < 0 || New_Index >= 9) return;
  Swing_HIndex[Mode_ID] = New_Index;
  Mark_State_Changed();
}
void Set_FanSpeed(int New_Speed){
  if (New_Speed < 0 || New_Speed >= 5) return;
  FanSpeed[Mode_ID] = New_Speed;
  Mark_State_Changed();
}
void Main_Power() {
  bool wasOn = powerOn;
  powerOn = !powerOn;
  if (wasOn && !powerOn && Clean_Scheduled && Wet_Mode) {
    Serial.println("Self cleaning cycle running to dry the A/C.");
    Cleaning_Active = true;
    Clean_Scheduled = false;
  } else if (powerOn) {
    Cleaning_Active = false;
  }
  Mark_State_Changed();
}

void TempUp() {
  if (Mode_ID == 0) {
    if (Auto_OffsetC < max_Auto_OffsetC) {
      Auto_OffsetC = Auto_OffsetC + 1;
      Mark_State_Changed();
    }
  } else if (Mode_ID == 1 || Mode_ID == 2 || Mode_ID == 3) {
    if (tempC[Mode_ID] < max_tempC) {
      tempC[Mode_ID] = tempC[Mode_ID] + 1;
      Mark_State_Changed();
    }
  }
    // do nothing for fan (mode 4)

}
void TempDown() {
  if (Mode_ID == 0) {
    if (Auto_OffsetC > min_Auto_OffsetC) {
      Auto_OffsetC = Auto_OffsetC - 1;
      Mark_State_Changed();
    }
  } else if (Mode_ID == 1 || Mode_ID == 2 || Mode_ID == 3) {
    if (tempC[Mode_ID] > min_tempC) {
      tempC[Mode_ID] = tempC[Mode_ID] - 1;
      Mark_State_Changed();
    }
  }
  // do nothing for fan (mode 4)
}

void Print_State() {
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

void High_Power() {
  if (Mode_ID == 3 || Mode_ID == 4) {
    PowerMode = NORMAL;
    Mark_State_Changed();
    return;
  }
  PowerMode = (PowerMode == HIGH_POWER) ? NORMAL : HIGH_POWER;
  Mark_State_Changed();
}

void Eco() {
  if (Mode_ID == 4) {
    PowerMode = NORMAL;
    Mark_State_Changed();
    return;
  }
  PowerMode = (PowerMode == ECONOMY) ? NORMAL : ECONOMY;
  Mark_State_Changed();
}

void AllergenClear() {
  Allergen_Clr = !Allergen_Clr;
  Mark_State_Changed();
}

void Clean() {
  if (Mode_ID == 2 || Mode_ID == 4) {
    Clean_Scheduled = false;
    Mark_State_Changed();
    return;
  }
  Clean_Scheduled = !Clean_Scheduled;
  Mark_State_Changed();
}


void Mark_State_Changed() {
  State_Changed = true;
  Last_Change = millis();
}
void Load_State() {
  prefs.begin("ac_state", true);
  powerOn = prefs.getBool("powerOn", powerOn);
  Mode_ID = constrain(prefs.getInt("Mode_ID", Mode_ID), 0, 4);
  Auto_OffsetC = constrain(prefs.getInt("Auto_OffsetC", Auto_OffsetC), min_Auto_OffsetC, max_Auto_OffsetC);
  PowerMode = static_cast<ActivePowerMode>(constrain(prefs.getInt("PowerMode", PowerMode), 0, 2));
  Allergen_Clr = prefs.getBool("Allergen_Clr", Allergen_Clr);
  Clean_Scheduled = prefs.getBool("Clean_Scheduled", Clean_Scheduled);
  prefs.getBytes("tempC", tempC, sizeof(tempC));
  prefs.getBytes("FanSpeed", FanSpeed, sizeof(FanSpeed));
  prefs.getBytes("Swing_VIndex", Swing_VIndex, sizeof(Swing_VIndex));
  prefs.getBytes("Swing_HIndex", Swing_HIndex, sizeof(Swing_HIndex));
  prefs.end();

  for (int i = 0; i < 5; i++) {
    tempC[i] = constrain(tempC[i], min_tempC, max_tempC);
    FanSpeed[i] = constrain(FanSpeed[i], 0, 4);
    Swing_VIndex[i] = constrain(Swing_VIndex[i], 0, 6);
    Swing_HIndex[i] = constrain(Swing_HIndex[i], 0, 8);
  }
  Apply_Mode_Rules();
  State_Changed = false;
}

void Update_Flash() {
  if (!State_Changed || millis() - Last_Change < 2000) return;
  prefs.begin("ac_state", false);
  prefs.putBool("powerOn", powerOn);
  prefs.putInt("Mode_ID", Mode_ID);
  prefs.putInt("Auto_OffsetC", Auto_OffsetC);
  prefs.putInt("PowerMode", static_cast<int>(PowerMode));
  prefs.putBool("Allergen_Clr", Allergen_Clr);
  prefs.putBool("Clean_Scheduled", Clean_Scheduled);
  prefs.putBytes("tempC", tempC, sizeof(tempC));
  prefs.putBytes("FanSpeed", FanSpeed, sizeof(FanSpeed));
  prefs.putBytes("Swing_VIndex", Swing_VIndex, sizeof(Swing_VIndex));
  prefs.putBytes("Swing_HIndex", Swing_HIndex, sizeof(Swing_HIndex));
  prefs.end();
  State_Changed = false;
}