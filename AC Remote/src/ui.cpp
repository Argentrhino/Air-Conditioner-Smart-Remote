#include "ui.h"
#include <Arduino.h>
#include "pins.h"
#include "ac_state.h"
bool UI_Changed = true;
int page = 0;  // 0 = main, 1 = clean/timers, 2 = settings
int brightness = 80;
bool hit(int x, int y, int bx, int by, int bw, int bh) {
  if (x >= bx && x <= bx + bw && y >= by && y <= by + bh) {
    return true;
  }
  return false;
}
void set_Page(int nextPage) {
  if (nextPage < 0) nextPage = 2;
  if (nextPage > 2) nextPage = 0;
  page = nextPage;
  UI_Changed = true;
}
void Start_UI() {
  page = 0;
  UI_Changed = true;
}
void handle_Touch(int x, int y) {
  // Left/right edge arrows
  if (hit(x, y, 0, 120, 24, 80)) {
    set_Page(page - 1);
    return;
  }
  if (hit(x, y, 456, 120, 24, 80)) {
    set_Page(page + 1);
    return;
  }
  // Page indicator dots
  if (hit(x, y, 210, 8, 18, 18)) { set_Page(0); return; }
  if (hit(x, y, 231, 8, 18, 18)) { set_Page(1); return; }
  if (hit(x, y, 252, 8, 18, 18)) { set_Page(2); return; }

  // Page 0: main controls
  if (page == 0) {
    if (hit(x, y, 28, 228, 96, 82)) { Main_Power(); UI_Changed = true; }
    else if (hit(x, y, 356, 228, 96, 82)) { Set_Mode((Mode_ID + 1) % 5); UI_Changed = true; }
    else if (hit(x, y, 32, 112, 52, 64)) { TempDown(); UI_Changed = true; }
    else if (hit(x, y, 230, 82, 52, 88)) { TempUp(); UI_Changed = true; }
    else if (hit(x, y, 364, 6, 88, 64)) { Set_FanSpeed((FanSpeed[Mode_ID] + 1) % 5); UI_Changed = true; }
    else if (hit(x, y, 142, 34, 56, 44)) { Set_Swing_V((Swing_VIndex[Mode_ID] + 1) % 7); UI_Changed = true; }
    else if (hit(x, y, 206, 34, 56, 44)) { Set_Swing_H((Swing_HIndex[Mode_ID] + 1) % 9); UI_Changed = true; }
  }






  // Page 1: clean and allergen
  if (page == 1) {
    if (hit(x, y, 350, 8, 96, 34)) { toggleClean(); UI_Changed = true; }
    else if (hit(x, y, 28, 56, 156, 44)) { toggleAllergenClear(); UI_Changed = true; }
  }

  // Page 2: brightness slider
  if (page == 2) {
    if (hit(x, y, 64, 135, 352, 40)) {
      int pct = ((x - 64) * 100) / 352;
      if (pct < 10) pct = 10;
      if (pct > 100) pct = 100;
      brightness = pct;
      UI_Changed = true;
    }
  }
}




void update_UI() {
  if (!UI_Changed) return;
  Serial.print("Page ");
  Serial.print(page + 1);
  Serial.print(" | Power: ");
  Serial.print(powerOn ? "ON" : "OFF");
  Serial.print(" | Mode: ");
  Serial.println(modes[Mode_ID]);

  UI_Changed = false;
}