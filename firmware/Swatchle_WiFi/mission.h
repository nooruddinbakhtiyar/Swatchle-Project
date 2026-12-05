#pragma once

// The daily mission: find a real-world colour that matches the target.
// Shared by the on-device UI and the web control panel.

#include "color_utils.h"

struct MissionState {
  RgbColor target;           // colour to find (can be changed from the web page)
  RgbColor user;             // last scanned colour
  bool     hasUserColor;     // false until something is scanned for this target
  int      accuracyPercent;  // rounded match of user vs target, 0-100
};

extern MissionState mission;

// Sets a new target colour and clears the previous scan.
void missionSetTarget(const RgbColor &target);

// Records a scanned colour and scores it against the target.
void missionSetUserColor(const RgbColor &scanned);
