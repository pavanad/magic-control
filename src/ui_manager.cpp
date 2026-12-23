#include "ui_manager.h"

#include <M5StickCPlus2.h>

namespace {
constexpr uint8_t NORMAL_BRIGHTNESS = 180;
constexpr uint8_t DIM_BRIGHTNESS = 25;
constexpr uint16_t STATUS_BACKGROUND = BLACK;

struct MenuItemStyle {
  ScreenId id;
  const char *title;
  uint16_t color;
  uint16_t background;
};

constexpr MenuItemStyle MENU_ITEMS[] = {
    {ScreenId::CONTROL, "Controlar", 0x249F, 0x112D},
    {ScreenId::WIFI_SETUP, "Config. Wi-Fi", 0x2D46, 0x12A3},
    {ScreenId::HA_SETUP, "Config. HA", 0x783F, 0x3017},
};

const MenuItemStyle &menuItemStyle(ScreenId screen) {
  for (const auto &item : MENU_ITEMS) {
    if (item.id == screen) return item;
  }
  return MENU_ITEMS[0];
}

const char *screenTitle(ScreenId screen) {
  switch (screen) {
    case ScreenId::HOME: return "MagicControl";
    case ScreenId::CONTROL: return "Controlar";
    case ScreenId::WIFI_SETUP: return "Config. Wi-Fi";
    case ScreenId::HA_SETUP: return "Config. HA";
  }
  return "MagicControl";
}

void drawStatusBar(const UiState &state) {
  M5.Display.fillRect(0, 0, M5.Display.width(), 20, STATUS_BACKGROUND);
  M5.Display.setTextSize(1);
  M5.Display.setTextDatum(top_left);
  M5.Display.setTextColor(YELLOW, STATUS_BACKGROUND);
  M5.Display.drawString("Media", 4, 5);

  M5.Display.setTextDatum(top_center);
  M5.Display.setTextColor(LIGHTGREY, STATUS_BACKGROUND);
  M5.Display.drawString("WiFi --", M5.Display.width() / 2, 5);

  char battery[12];
  if (state.batteryLevel < 0) {
    snprintf(battery, sizeof(battery), "BAT --");
  } else {
    snprintf(battery, sizeof(battery), "%d%%", state.batteryLevel);
  }
  const uint16_t color = state.batteryLevel < 0 ? LIGHTGREY :
      (state.batteryLevel <= 20 ? RED :
       (state.batteryLevel <= 50 ? YELLOW : GREEN));
  M5.Display.setTextDatum(top_right);
  M5.Display.setTextColor(color, STATUS_BACKGROUND);
  M5.Display.drawString(battery, M5.Display.width() - 4, 5);
}

void drawMenuIcon(ScreenId screen, int x, int y, uint16_t color) {
  if (screen == ScreenId::CONTROL) {
    M5.Display.drawLine(x - 9, y - 10, x + 9, y - 10, color);
    M5.Display.drawLine(x - 9, y, x + 9, y, color);
    M5.Display.drawLine(x - 9, y + 10, x + 9, y + 10, color);
    M5.Display.fillCircle(x - 3, y - 10, 2, color);
    M5.Display.fillCircle(x + 5, y, 2, color);
    M5.Display.fillCircle(x, y + 10, 2, color);
  } else if (screen == ScreenId::WIFI_SETUP) {
    M5.Display.drawLine(x - 10, y - 3, x, y - 11, color);
    M5.Display.drawLine(x, y - 11, x + 10, y - 3, color);
    M5.Display.drawLine(x - 6, y + 3, x, y - 3, color);
    M5.Display.drawLine(x, y - 3, x + 6, y + 3, color);
    M5.Display.fillCircle(x, y + 9, 2, color);
  } else {
    M5.Display.drawLine(x - 11, y - 1, x, y - 11, color);
    M5.Display.drawLine(x, y - 11, x + 11, y - 1, color);
    M5.Display.drawRect(x - 8, y - 1, 16, 13, color);
    M5.Display.fillRect(x - 2, y + 5, 4, 7, color);
  }
}

void drawMenu(const UiState &state) {
  const auto &item = menuItemStyle(state.selectedScreen);
  const int cardX = 18;
  const int cardY = 31;
  const int cardWidth = M5.Display.width() - 36;
  const int cardHeight = 58;
  const uint16_t cardBackground = item.background;

  M5.Display.fillRoundRect(cardX, cardY, cardWidth, cardHeight, 10,
                           cardBackground);
  M5.Display.drawRoundRect(cardX, cardY, cardWidth, cardHeight, 10, item.color);
  drawMenuIcon(item.id, cardX + 33, cardY + cardHeight / 2, WHITE);
  M5.Display.setTextDatum(middle_left);
  M5.Display.setTextSize(2);
  M5.Display.setTextColor(WHITE, cardBackground);
  if (item.id == ScreenId::WIFI_SETUP) {
    M5.Display.drawString("Config.", cardX + 58, cardY + cardHeight / 2 - 9);
    M5.Display.drawString("Wi-Fi", cardX + 58, cardY + cardHeight / 2 + 10);
  } else {
    M5.Display.drawString(item.title, cardX + 58, cardY + cardHeight / 2);
  }

  const int dotSpacing = 12;
  const int dotsWidth = (sizeof(MENU_ITEMS) / sizeof(MENU_ITEMS[0]) - 1) * dotSpacing;
  const int firstDotX = M5.Display.width() / 2 - dotsWidth / 2;
  for (size_t i = 0; i < sizeof(MENU_ITEMS) / sizeof(MENU_ITEMS[0]); ++i) {
    const bool selected = MENU_ITEMS[i].id == state.selectedScreen;
    M5.Display.fillCircle(firstDotX + i * dotSpacing, 105, selected ? 3 : 2,
                          selected ? item.color : DARKGREY);
  }

  M5.Display.setTextDatum(middle_center);
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(LIGHTGREY, BLACK);
  M5.Display.drawString("B: proximo     A: abrir", 120, 124);
}
}  // namespace

void uiBegin() {
  M5.Display.setRotation(1);
  M5.Speaker.setVolume(128);
  M5.Display.setBrightness(NORMAL_BRIGHTNESS);
}

void uiRender(const UiState &state) {
  M5.Display.fillScreen(BLACK);
  drawStatusBar(state);
  M5.Display.setTextDatum(middle_center);
  M5.Display.setTextColor(WHITE, BLACK);

  if (state.screen == ScreenId::HOME) {
    drawMenu(state);
    return;
  }

  M5.Display.setTextSize(2);
  M5.Display.drawString(screenTitle(state.screen), 120, 57);
  M5.Display.setTextSize(1);
  M5.Display.drawString("Em breve", 120, 83);
  M5.Display.drawString("Qualquer botao: voltar", 120, 112);
}

void uiUpdateBattery(UiState &state) {
  state.batteryLevel = M5.Power.getBatteryLevel();
  state.lastBatteryUpdateAt = millis();
  uiRender(state);
}

void uiWake(UiState &state) {
  M5.Display.setBrightness(NORMAL_BRIGHTNESS);
  state.screenDimmed = false;
  state.lastInteractionAt = millis();
}

void uiDim(UiState &state) {
  M5.Display.setBrightness(DIM_BRIGHTNESS);
  state.screenDimmed = true;
}

void uiPlayClick() {
  M5.Speaker.tone(1100, 50);
}
