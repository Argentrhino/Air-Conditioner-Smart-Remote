#include <ui.h>
#include <Arduino.h>
#include "pins.h"
#include <ac_state.h>
bool UI_Changed = true;
int Current_Page = 0; // 0 is home, 1 is timers and clean, 2 contains system settings
bool hitBox(int tx, int ty, int bx, int by, int bw, int bh) {
  return (tx >= bx) && (tx <= bx + bw) && (ty >= by) && (ty <= by + bh);
}
if (Current_Page > 0 && hitBox(x, y, leftArrowX, leftArrowY, leftArrowW, leftArrowH)) {
  Current_Page--;
  UI_Changed= true;
  return;
}

if (Current_Page < 2 && hitBox(x, y, rightArrowX, rightArrowY, rightArrowW, rightArrowH)) {
  Current_Page++;
  UI_Changed= true;
  return;
}