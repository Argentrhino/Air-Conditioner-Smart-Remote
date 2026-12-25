#include "sensors_driver.h"
#include <Arduino.h>
#include <Wire.h>
#include "pins.h"
#include "ac_state.h"
void initialise_Sensors() {
  Wire.begin(CTP_SDA_PIN, CTP_SCL_PIN);
}
void update_Sensors() {
  // TODO: get the SHT41 readings over Wire once I get my hardware
  Room_TempC = 23.5;
  Room_HumidityRh = 50.0;
}
void print_Sensors() {
  Serial.print("Temp: ");
  Serial.print(Room_TempC);
  Serial.print("C, Humidity: ");
  Serial.print(Room_HumidityRh);
  Serial.println("%");
}
