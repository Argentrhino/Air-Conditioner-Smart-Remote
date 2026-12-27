#include "ui.h"
#include <Arduino.h>
#include "pins.h"
#include "ac_state.h"
#include "ir_driver.h"

bool UI_Changed = true;
int page = 0;        
int brightness = 80;

enum ActiveMenu { MENU_NONE = 0, MENU_MODE, MENU_SWING_V, MENU_SWING_H, MENU_FAN };
static ActiveMenu Active_Menu = MENU_NONE;
static int pendingIndex = 0;
static unsigned long Time_Menu_Open = 0;
static const unsigned long MENU_TIMEOUT_MS = 60000;

static bool hit(int x, int y, int bx, int by, int bw, int bh) {
  return x >= bx && x <= bx + bw && y >= by && y <= by + bh;
}
static bool UseHighPower() { return Mode_ID != 3 && Mode_ID != 4; }
static bool UseEconomy()    { return Mode_ID != 4; }

static void Open_Menu(ActiveMenu m, int idx) {
  Active_Menu = m;
  pendingIndex = idx;
  Time_Menu_Open = millis();
  UI_Changed = true;
}

static void confirmMenu() {
  if (Active_Menu == MENU_MODE)
  Set_Mode(pendingIndex);
  if (Active_Menu == MENU_SWING_V)
  Set_Swing_V(pendingIndex);
  if (Active_Menu == MENU_SWING_H)
  Set_Swing_H(pendingIndex);
  if (Active_Menu == MENU_FAN)
  Set_FanSpeed(pendingIndex);
  Send_Packet(Build_Packet());
  Active_Menu = MENU_NONE;
  UI_Changed = true;
}

void Current_Page(int Next_Page) {
  if (Next_Page < 0) Next_Page = 0;
  if (Next_Page > 2) Next_Page = 2;
  if (Next_Page == page) return;
  page = Next_Page;
  Active_Menu = MENU_NONE;
  UI_Changed = true;
}

void Start_UI() {
  page = 0;
  Active_Menu = MENU_NONE;
  UI_Changed = true;
}

void handle_Touch(int x, int y) {
  if (Active_Menu != MENU_NONE) {
    if (hit(x, y, 180, 260, 120, 48)) { confirmMenu(); return; }
    int count = (Active_Menu == MENU_MODE) ? 5 : (Active_Menu == MENU_SWING_V) ? 7 : (Active_Menu == MENU_SWING_H) ? 9 : 5;
    for (int i = 0; i < count; i++) {
      int bx = 36 + (i % 3) * 138;
      int by = 44 + (i / 3) * 70;
      if (hit(x, y, bx, by, 132, 64)) { pendingIndex = i; Time_Menu_Open = millis(); UI_Changed = true; return; }
    }
    return;
  }

  // Edge arrows (hidden at bounds)
  if (page > 0 && hit(x, y, 0, 120, 24, 80)) { Current_Page(page - 1); return; }
  if (page < 2 && hit(x, y, 456, 120, 24, 80)) { Current_Page(page + 1); return; }

  // Top indicator dots
  if (hit(x, y, 207, 6, 22, 22)) { Current_Page(0); return; }
  if (hit(x, y, 229, 6, 22, 22)) { Current_Page(1); return; }
  if (hit(x, y, 251, 6, 22, 22)) { Current_Page(2); return; }

  if (page == 0) {
    if (hit(x, y, 32, 12, 104, 34) && UseEconomy())    { Eco();   Send_Packet(Build_Packet()); UI_Changed = true; }
    if (hit(x, y, 32, 50, 104, 34) && UseHighPower()) { High_Power(); Send_Packet(Build_Packet()); UI_Changed = true; }
    if (hit(x, y, 148, 18, 86, 54)) { Open_Menu(MENU_SWING_V, Swing_VIndex[Mode_ID]); }
    if (hit(x, y, 242, 18, 86, 54)) { Open_Menu(MENU_SWING_H, Swing_HIndex[Mode_ID]); }
    if (hit(x, y, 344, 12, 104, 66)) { Open_Menu(MENU_FAN, FanSpeed[Mode_ID]); }
    if (hit(x, y, 326, 104, 64, 56)) { TempUp();   Send_Packet(Build_Packet()); UI_Changed = true; }
    if (hit(x, y, 326, 168, 64, 56)) { TempDown(); Send_Packet(Build_Packet()); UI_Changed = true; }
    if (hit(x, y, 32, 244, 96, 64))  { Main_Power(); Send_Packet(Build_Packet()); UI_Changed = true; }
    if (hit(x, y, 252, 244, 196, 64)) { Open_Menu(MENU_MODE, Mode_ID); }
  } else if (page == 1) {
    if (hit(x, y, 350, 8, 96, 34))  { Clean(); UI_Changed = true; }
    if (hit(x, y, 28, 56, 156, 44)) { AllergenClear(); UI_Changed = true; }
  } else if (page == 2) {
    if (hit(x, y, 64, 135, 352, 40)) {
      brightness = constrain(((x - 64) * 100) / 352, 10, 100);
      UI_Changed = true;
    }
  }
}

void Update_UI() {
  if (Active_Menu != MENU_NONE && (millis() - Time_Menu_Open >= MENU_TIMEOUT_MS)) {
    Active_Menu = MENU_NONE;
    UI_Changed = true;
    return;
  }
  if (!UI_Changed) return;
  UI_Changed = false;
}