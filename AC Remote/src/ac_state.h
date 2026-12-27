#pragma once
void Load_State();
void Mark_State_Changed();
void Update_Flash();








enum ActivePowerMode { NORMAL, HIGH_POWER, ECONOMY };
void Main_Power();
extern ActivePowerMode PowerMode;
const char* PowerModeName();
void High_Power();
void Eco();
extern bool powerOn;
extern int tempC[5];
extern int Auto_OffsetC;
extern int min_Auto_OffsetC;
extern int max_Auto_OffsetC;
extern bool Allergen_Clr;
void AllergenClear();
extern bool Clean_Scheduled;
extern bool Cleaning_Active;
void Clean();
extern bool Wet_Mode;
extern const char* modes[5];
void Set_Mode(int New_Mode);
extern int Mode_ID;
extern const char* fanSpeeds[5];
extern int FanSpeed[5];
void Set_FanSpeed(int New_Speed);
extern const char* Swing_V[7];
extern const char* Swing_H[9];

void Set_Swing_V(int New_Index);
void Set_Swing_H(int New_Index);
extern int Swing_VIndex[5];
extern int Swing_HIndex[5];
extern int min_tempC;
extern int max_tempC;

void TempUp();
void TempDown();
extern float Room_TempC;
extern float Room_HumidityRh;


void Print_State();