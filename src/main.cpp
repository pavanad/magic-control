#include <M5StickCPlus2.h>

#include "app_types.h"
#include "ui_manager.h"

namespace {
constexpr unsigned long DIM_AFTER_MS = 10000;
constexpr unsigned long BATTERY_UPDATE_INTERVAL_MS = 10000;
constexpr ScreenId MENU_ITEMS[] = {
    ScreenId::CONTROL, ScreenId::WIFI_SETUP, ScreenId::HA_SETUP};
constexpr size_t MENU_ITEM_COUNT = sizeof(MENU_ITEMS) / sizeof(MENU_ITEMS[0]);

UiState ui;

void moveSelectionForward() {
  size_t index = 0;
  while (index < MENU_ITEM_COUNT && MENU_ITEMS[index] != ui.selectedScreen) {
    ++index;
  }
  ui.selectedScreen = MENU_ITEMS[(index + 1) % MENU_ITEM_COUNT];
}

void enterSelectedScreen() {
  ui.screen = ui.selectedScreen;
  uiRender(ui);
}

void returnToHome() {
  ui.screen = ScreenId::HOME;
  uiRender(ui);
}
}  // namespace

void setup() {
  auto config = M5.config();
  StickCP2.begin(config);
  Serial.begin(115200);

  uiBegin();
  ui.lastInteractionAt = millis();
  uiUpdateBattery(ui);
}

void loop() {
  delay(10);
  StickCP2.update();

  const bool buttonA = M5.BtnA.wasClicked();
  const bool buttonB = M5.BtnB.wasClicked();
  const bool buttonPower = M5.BtnPWR.wasClicked();
  const bool anyButton = buttonA || buttonB || buttonPower;

  if (millis() - ui.lastBatteryUpdateAt >= BATTERY_UPDATE_INTERVAL_MS) {
    uiUpdateBattery(ui);
  }

  // The first click only wakes the screen; it must not trigger navigation.
  if (ui.screenDimmed && anyButton) {
    uiWake(ui);
    uiRender(ui);
    return;
  }

  if (anyButton) {
    uiWake(ui);
    uiPlayClick();

    if (ui.screen != ScreenId::HOME) {
      returnToHome();
    } else if (buttonB) {
      moveSelectionForward();
      uiRender(ui);
    } else if (buttonA || buttonPower) {
      enterSelectedScreen();
    }
    return;
  }

  if (ui.screen == ScreenId::HOME && !ui.screenDimmed &&
      millis() - ui.lastInteractionAt >= DIM_AFTER_MS) {
    uiDim(ui);
  }
}
