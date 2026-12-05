#include "mission.h"

static constexpr RgbColor DEFAULT_TARGET = { 0x6E, 0x08, 0x1A };  // #6E081A
static constexpr RgbColor NO_SCAN_GREY   = { 0x80, 0x80, 0x80 };  // #808080

MissionState mission = { DEFAULT_TARGET, NO_SCAN_GREY, false, 0 };

void missionSetTarget(const RgbColor &target) {
  mission.target          = target;
  mission.user            = NO_SCAN_GREY;
  mission.hasUserColor    = false;
  mission.accuracyPercent = 0;
}

void missionSetUserColor(const RgbColor &scanned) {
  mission.user            = scanned;
  mission.hasUserColor    = true;
  mission.accuracyPercent = (int)(colorMatchPercent(mission.target, scanned) + 0.5f);
}
