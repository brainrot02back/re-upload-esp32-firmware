#include "hijack_ui.h"
#include "rf_scanner.h"
#include "ir_hijacker.h"
#include <TFT_eSPI.h>

extern TFT_eSPI tft;

int selectedHijack = 0;
unsigned long lastInput = 0;
const uint16_t debounceDelay = 150;

#define BTN_UP 12
#define BTN_DOWN 13
#define BTN_SELECT 14

void drawHijackMenu() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  for (int i = 0; i < getDiscoveredCount(); i++) {
    auto device = getDiscoveredDevice(i);
    if (i == selectedHijack) {
      tft.setTextColor(TFT_BLACK, TFT_CYAN);
    } else {
      tft.setTextColor(TFT_CYAN, TFT_BLACK);
    }
    tft.drawString(device.label, 20, 30 + i * 25);
  }
}

void handleHijackInput() {
  if (millis() - lastInput < debounceDelay) return;

  if (digitalRead(BTN_UP) == LOW) {
    selectedHijack = (selectedHijack - 1 + getDiscoveredCount()) % getDiscoveredCount();
    drawHijackMenu();
    lastInput = millis();
  }

  if (digitalRead(BTN_DOWN) == LOW) {
    selectedHijack = (selectedHijack + 1) % getDiscoveredCount();
    drawHijackMenu();
    lastInput = millis();
  }

  if (digitalRead(BTN_SELECT) == LOW) {
    auto device = getDiscoveredDevice(selectedHijack);
    sendIRCommand(device.irCode, device.protocol);
    lastInput = millis();
  }
}
