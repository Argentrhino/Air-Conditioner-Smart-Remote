#include <Arduino.h>
#include "ac_state.h"

static AcState g_acState;

void setup() {
    Serial.begin(115200);
    g_acState.setPower(true, millis());
    g_acState.setMode(AcMode::Cool, millis());
    g_acState.setTemp(25, millis());
}
void loop(){
}