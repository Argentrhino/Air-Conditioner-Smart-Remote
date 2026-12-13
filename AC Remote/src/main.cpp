#include <Arduino.h>
#define IR_RX_PIN 14
#define IR_TX_PIN 3
#define LCD_CS_PIN 1
#define LCD_RST_PIN 18
#define CTP_RST_PIN 7
#define CTP_INT_PIN 6
#define LCD_LED_PIN 2
#define LCD_RS_PIN 4
#define SD_CS_PIN 5
#define CTP_SDA_PIN 19
#define CTP_SCL_PIN 20
#define SCK_PIN 23
#define MISO_PIN 21
#define MOSI_PIN 22

bool powerOn=false;
int tempC = 24;
const char* modes[5] = {"AUTO", "COOL", "HEAT", "DRY", "FAN"};
const char* vSwing[7] = {"Off", "P1", "P2", "P3", "P4", "P5", "AUTO"};
const char* hSwing[9] = {"Off", "Max_Left", "Left", "Centre", "Right", "Max_Right", "Converge", "Diverge", "Auto"};
const char* fanSpeeds[5] = {"AUTO", "HI", "MED", "LO", "ULO"};
enum ActivePowerMode { NORMAL, HIGH_POWER, ECONOMY };
int modeIndex = 1;
int vSwingIndex = 0;
int hSwingIndex = 0;
int min_tempC = 18;
int max_tempC = 30;
int fanIndex = 0;
ActivePowerMode PowerMode = NORMAL;
const char* PowerModeName() {
  if (PowerMode == HIGH_POWER) return "HIGH_POWER";
  if (PowerMode == ECONOMY) return "ECONOMY";
  return "NORMAL";
}
void nextMode() {
modeIndex=(modeIndex+1)%5;

}
void nextVSwing() {
vSwingIndex=(vSwingIndex+1)%7;

}
void nextHSwing() {
hSwingIndex=(hSwingIndex+1)%9;

}
void togglePower() {
    powerOn = !powerOn;
   
}
void TempUp() {
    if (tempC < max_tempC) {
        tempC = tempC + 1;
    }

}

void TempDown() {
    if (tempC > min_tempC) 
    {tempC = tempC - 1;
    }
   
}
void nextFanSpeed() {
    fanIndex = (fanIndex + 1) %5;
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
Serial.println(tempC);
Serial.print("V-Swing: ");
Serial.println(vSwing[vSwingIndex]);
Serial.print("H-Swing: ");
Serial.println(hSwing[hSwingIndex]);
}
void sendAcCommand() {
  if (!powerOn) {
    Serial.println("TX: OFF");
    return;
  }
  Serial.print("TX: ");
  Serial.print(modes[modeIndex]);
  Serial.print(", ");
  Serial.print(tempC);
  Serial.println("C");
}

void initialisePins() {
pinMode(IR_RX_PIN, INPUT);
pinMode(IR_TX_PIN, OUTPUT);
digitalWrite(IR_TX_PIN, LOW);
pinMode(LCD_CS_PIN, OUTPUT);
digitalWrite(LCD_CS_PIN, HIGH);
pinMode(LCD_RST_PIN, OUTPUT);
digitalWrite(LCD_RST_PIN, HIGH);
pinMode(CTP_RST_PIN, OUTPUT);
digitalWrite(CTP_RST_PIN, HIGH);
pinMode(SD_CS_PIN, OUTPUT);
digitalWrite(SD_CS_PIN, HIGH);
pinMode(LCD_LED_PIN, OUTPUT);
digitalWrite(LCD_LED_PIN, HIGH);
pinMode(LCD_RS_PIN, OUTPUT);
digitalWrite(LCD_RS_PIN, LOW);
pinMode(CTP_INT_PIN, INPUT);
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




void setup() {
Serial.begin(115200);
Serial.println(tempC);
Serial.println(modes[modeIndex]);
nextMode();
nextVSwing();
nextHSwing();
togglePower();
printState();
initialisePins();
sendAcCommand();
}
void loop() {
int irVal = digitalRead(IR_RX_PIN);
}