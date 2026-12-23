#pragma once

#include <stdint.h>

enum class ScreenId : uint8_t {
  HOME,
  CONTROL,
  WIFI_SETUP,
  HA_SETUP,
};

struct UiState {
  ScreenId screen = ScreenId::HOME;
  ScreenId selectedScreen = ScreenId::CONTROL;
  int batteryLevel = -1;
  unsigned long lastInteractionAt = 0;
  unsigned long lastBatteryUpdateAt = 0;
  bool screenDimmed = false;
};
