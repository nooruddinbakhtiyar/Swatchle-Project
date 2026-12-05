#pragma once

// On-screen UI: public interface used by the main loop and the web server.
// Screens, theme and shared widgets are declared in ui_internal.h.

enum UiScreen {
  UI_HOME,      // menu (ui_home.cpp)
  UI_APP,       // connectivity status (ui_app.cpp)
  UI_DRAW,      // finger drawing (ui_draw.cpp)
  UI_MISSION    // daily colour mission (ui_mission.cpp)
};

void     uiBegin();                       // show the home screen
void     uiOnTouch(int x, int y);         // call from loop() while the screen is touched
void     uiOnRelease();                   // call from loop() while it is not
UiScreen uiCurrentScreen();
void     uiShowScreen(UiScreen screen);   // switch to (or redraw) a screen
