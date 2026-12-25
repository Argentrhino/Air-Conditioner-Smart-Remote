#include <Arduino.h>
#include "pins.h"
#include "ac_state.h"
#include "ir_driver.h"
#include "sensors_driver.h"
#include "web_ui.h"
#include "ui.h"
void sendAcCommand() {
  if (!powerOn) {
    Serial.println("TX: OFF");
    return;
  }
  Serial.print("TX: ");
  Serial.print(modes[Mode_ID]);
  Serial.print(", ");
  if (Mode_ID == 0) {
    Serial.print(Auto_OffsetC);
  } else if (Mode_ID == 4) {
    Serial.print("N/A");
  } else {
    Serial.print(tempC[Mode_ID]);
  }
  Serial.println("C");
}

void pin_setup() {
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




void setup() {
Serial.begin(115200);
Load_State();
if (Mode_ID == 0) {
    Serial.println(Auto_OffsetC);
  } else if (Mode_ID == 4) {
    Serial.println("N/A");
  } else {
    Serial.println(tempC[Mode_ID]);
  }
Serial.println(modes[Mode_ID]);

Set_Mode(0);
Set_Swing_V(0);
Set_Swing_H(0);
Main_Power();
printState();
pin_setup();
sendAcCommand();
initialise_IR();
initialise_Sensors();
update_Sensors();
print_Sensors();
Send_Packet(Build_Packet());
Start_UI();
update_UI();
Start_WebUI();
}



void loop() {
int irVal = digitalRead(IR_RX_PIN);
update_UI();
update_WebUI();
Update_Flash();
} //this isn't used for now