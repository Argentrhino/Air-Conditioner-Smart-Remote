#include "web_ui.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "ac_state.h"
#include "ui.h"
namespace {
// TODO: Move my wifi name and pw to secrets before connecting.
constexpr const char* kWifiSsid = "";
constexpr const char* kWifiPass = "";
WebServer server(80);
bool Web_Active = false;
String buildStatusJson() {
  String json = "{";
  json += "\"power\":" + String(powerOn ? "true" : "false") + ",";
  json += "\"mode\":\"" + String(modes[modeIndex]) + "\",";
  json += "\"modeIndex\":" + String(modeIndex) + ",";
  if (modeIndex == 0) {
    json += "\"tempMode\":\"offset\",";
    json += "\"tempOrOffset\":" + String(Auto_OffsetC) + ",";
  } else if (modeIndex == 4) {
    json += "\"tempMode\":\"none\",";
    json += "\"tempOrOffset\":null,";
  } else {
    json += "\"tempMode\":\"tempC\",";
    json += "\"tempOrOffset\":" + String(tempC[modeIndex]) + ",";
  }
  json += "\"fan\":\"" + String(fanSpeeds[fanIndex[modeIndex]]) + "\",";
  json += "\"powerMode\":\"" + String(PowerModeName()) + "\",";
  json += "\"vSwing\":\"" + String(Swing_V[Swing_VIndex[modeIndex]]) + "\",";
  json += "\"hSwing\":\"" + String(Swing_H[Swing_HIndex[modeIndex]]) + "\",";
  json += "\"allergen\":" + String(Allergen_Clr ? "true" : "false") + ",";
  json += "\"clean\":" + String(Clean_Scheduled ? "true" : "false") + ",";
  json += "\"roomTempC\":" + String(Room_TempC, 1) + ",";
  json += "\"roomHumidityRh\":" + String(Room_HumidityRh, 1);
  json += "}";
  return json;
}
void sendStatus() {
  server.send(200, "application/json", buildStatusJson());
}
void handleRoot() {
  static const char kHtml[] PROGMEM = R"HTML(
<!doctype html>
<html>
<head>
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>MHI AC Control</title>
<style>
  body{font-family:sans-serif;background:#111;color:#eee;max-width:460px;margin:24px auto;padding:0 16px}
  .row{display:flex;gap:8px;flex-wrap:wrap;margin:10px 0}
  button{background:#222;color:#eee;border:1px solid #444;padding:12px 14px;border-radius:8px;font-size:15px;cursor:pointer}
  button.on{border-color:#2ecc71;color:#2ecc71}
  pre{background:#1a1a1a;padding:12px;border-radius:8px;overflow:auto}
</style>
</head>
<body>
  <h2>MHI AC Controller</h2>
  <div class="row">
    <button onclick="act('/api/power')">Power</button>
    <button onclick="act('/api/mode')">Mode</button>
    <button onclick="act('/api/temp-down')">Temp -</button>
    <button onclick="act('/api/temp-up')">Temp +</button>
  </div>
  <div class="row">
    <button onclick="act('/api/fan')">Fan</button>
    <button onclick="act('/api/power-mode')">ECO / Boost</button>
    <button onclick="act('/api/swing-v')">V-Swing</button>
    <button onclick="act('/api/swing-h')">H-Swing</button>
  </div>
  <div class="row">
    <button onclick="act('/api/allergen')">Allergen</button>
    <button onclick="act('/api/clean')">Clean</button>
    <button onclick="refresh()">Refresh</button>
  </div>
  <pre id="out">Loading...</pre>
<script>
async function refresh(){
  const r = await fetch('/api/status');
  document.getElementById('out').textContent = JSON.stringify(await r.json(), null, 2);
}
async function act(path){
  await fetch(path, {method:'POST'});
  await refresh();
}
refresh();
</script>
</body>
</html>
)HTML";
  server.send_P(200, "text/html", kHtml);
}
void handleAction(void (*fn)()) {
  fn();
  UI_Changed = true;
  sendStatus();
}




void setupRoutes() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, sendStatus);
  server.on("/api/power", HTTP_POST, []() { handleAction(Main_Power); });
  server.on("/api/mode", HTTP_POST, []() { handleAction(nextMode); });
  server.on("/api/temp-up", HTTP_POST, []() { handleAction(TempUp); });
  server.on("/api/temp-down", HTTP_POST, []() { handleAction(TempDown); });
  server.on("/api/fan", HTTP_POST, []() { handleAction(nextFanSpeed); });
  server.on("/api/power-mode", HTTP_POST, []() { handleAction(cyclePowerMode); });
  server.on("/api/swing-v", HTTP_POST, []() { handleAction(nextSwing_V); });
  server.on("/api/swing-h", HTTP_POST, []() { handleAction(nextSwing_H); });
  server.on("/api/allergen", HTTP_POST, []() { handleAction(toggleAllergenClear); });
  server.on("/api/clean", HTTP_POST, []() { handleAction(toggleClean); });
}
}  

void initialise_WebUI() {
  if (kWifiSsid[0] == '\0') {
    Serial.println("[WEB] Wi-Fi SSID empty; skipping STA connect");
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(kWifiSsid, kWifiPass);
  Serial.print("[WEB] Connecting to ");
  Serial.println(kWifiSsid);

  unsigned long startMs = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startMs < 10000) {
    delay(250);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.print("[WEB] IP: ");
    Serial.println(WiFi.localIP());
    setupRoutes();
    server.begin();
    Web_Active = true;
  } else {
    Serial.println("[WEB] Wi-Fi timeout; continuing offline");
  }
}



void update_WebUI() {
  if (!Web_Active) return;
  server.handleClient();
}