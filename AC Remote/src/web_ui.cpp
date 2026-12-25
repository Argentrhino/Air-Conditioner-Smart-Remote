#include "web_ui.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "ac_state.h"
#include "ui.h"
bool Web_Started = false;
const char* wifi_ssid = "";
const char* wifi_pass = "";
WebServer server(80);
void Run_Action(void (*action)()) {
  action();
  UI_Changed = true;
  server.send(200, "text/plain", "OK");
}
void Start_WebUI(){
    if (wifi_ssid[0] == '\0') {
  return;
}
WiFi.begin(wifi_ssid, wifi_pass);
unsigned long startMs = millis();
while (WiFi.status() != WL_CONNECTED && millis() - startMs < 10000) {
  delay(200);
}
if (WiFi.status() != WL_CONNECTED) {
  return;
}
server.on("/status", HTTP_GET, []() {
  String body = "{";
  body += "\"power\":" + String(powerOn ? "true" : "false") + ",";
  body += "\"mode\":" + String(Mode_ID) + ",";
  body += "\"fan\":" + String(FanSpeed[Mode_ID]) + ",";
  body += "\"swing_v\":" + String(Swing_VIndex[Mode_ID]) + ",";
  body += "\"swing_h\":" + String(Swing_HIndex[Mode_ID]);
  body += "}";
  server.send(200, "application/json", body);
});
server.on("/swing-v", HTTP_POST, []() {
  if (server.hasArg("value")) {
    Set_Swing_V(server.arg("value").toInt());
  } else {
    Set_Swing_V((Swing_VIndex[Mode_ID] + 1) % 7);
  }
  UI_Changed = true;
  server.send(200, "text/plain", "OK");
});
server.on("/swing-h", HTTP_POST, []() {
  if (server.hasArg("value")) {
    Set_Swing_H(server.arg("value").toInt());
  } else {
    Set_Swing_H((Swing_HIndex[Mode_ID] + 1) % 9);
  }
  UI_Changed = true;
  server.send(200, "text/plain", "OK");
});
server.on("/temp-up", HTTP_POST, []() { Run_Action(TempUp); });
server.on("/temp-down", HTTP_POST, []() { Run_Action(TempDown); });
server.on("/fan", HTTP_POST, []() {
  if (server.hasArg("value")) {
    Set_FanSpeed(server.arg("value").toInt());
  } else {
    Set_FanSpeed((FanSpeed[Mode_ID] + 1) % 5);
  }
  UI_Changed = true;
  server.send(200, "text/plain", "OK");
});
server.on("/power-mode", HTTP_POST, []() {
  if (server.hasArg("mode")) {
    String m = server.arg("mode");
    if (m == "eco") {
      Run_Action(Eco);
      return;
    }
    if (m == "high") {
      Run_Action(High_Power);
      return;
    }
  }
  Run_Action(High_Power);
});
server.begin();
Web_Started = true;
}
void update_WebUI() {
  if (!Web_Started) {
    return;
  }
  server.handleClient();
}