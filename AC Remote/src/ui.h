#pragma once
#define UI_SCREEN_WIDTH 480
#define UI_SCREEN_HEIGHT 320
extern bool UI_Changed;
void initialise_UI();
void update_UI();
void handle_Touch(int x, int y);
