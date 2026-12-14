#pragma once



void Main_Power();
enum ActivePowerMode { NORMAL, HIGH_POWER, ECONOMY };
extern ActivePowerMode PowerMode;
const char* PowerModeName();
void cyclePowerMode();
extern bool powerOn;
extern int tempC[5];
extern int Auto_OffsetC;
extern int min_Auto_OffsetC;
extern int max_Auto_OffsetC;
extern bool Allergen_Clr;
void toggleAllergenClear();
extern bool Clean_Scheduled;
void toggleClean();
extern bool Wet_Mode;
extern const char* modes[5];
void nextMode();
extern int modeIndex;
extern const char* fanSpeeds[5];
extern int fanIndex[5];
void nextFanSpeed();
extern const char* Swing_V[7];
extern const char* Swing_H[9];

void nextSwing_V();
void nextSwing_H();
extern int Swing_VIndex[5];
extern int Swing_HIndex[5];
extern int min_tempC;
extern int max_tempC;

void TempUp();
void TempDown();
extern float Room_TempC;
extern float Room_HumidityRh;


void printState();