#include <Arduino.h>
#include "ac_state.h"
#include "ac_storage.h"
#include "ir_link.h"
#include "pins.h"

static AcState g_acState;
static void applyStateChange() {
    AcStorage::save(g_acState);
    IrLink::sendCurrentState(g_acState);
}
void setup() {
    Serial.begin(115200);
    IrLink::begin();
    AcStorage::load(g_acState);
    g_acState.setPower(true, millis());
    g_acState.setMode(AcMode::Cool, millis());
    g_acState.setTemp(25, millis());
}
void loop(){
}