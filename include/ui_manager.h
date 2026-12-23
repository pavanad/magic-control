#pragma once

#include "app_types.h"

void uiBegin();
void uiRender(const UiState &state);
void uiUpdateBattery(UiState &state);
void uiWake(UiState &state);
void uiDim(UiState &state);
void uiPlayClick();
