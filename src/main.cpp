#include <Arduino.h>
#include <TFT_eSPI.h>

#include "ir_hijacker.h"
#include "ble_scanner.h"
#include "subghz_logger.h"
#include "nfc_module.h"

#define VIBRATION_PIN 15
#define BUTTON_UP_PIN 12
#define BUTTON_DOWN_PIN 13
#define BUTTON_SELECT_PIN 14

TFT_eSPI tft = TFT_eSPI();

void vibrate(uint8_t duration = 50) {
  digitalWrite(VIBRATION_PIN, HIGH);
  delay(duration);
  digitalWrite(VIBRATION_PIN, LOW);
}

bool darkMode = true;

struct MenuItem {
  const char* label;
  const char* description;
  void (*action)();
};

void toggleTheme() {
  darkMode = !darkMode;
  drawMenuPage(selectedItem);
}

MenuItem menuItems[] = {
  {"IR Hijacker", "Capture & replay IR", openIRHijacker},
  {"BLE Scanner", "Scan BLE devices", openBLEScanner},
  {"SubGHz Logger", "Log SubGHz signals", openSubGHzLogger},
  {"Scan NFC", "Read NFC tags", scanNFCTag},
  {"Write NFC", "Write NFC tag", []() { writeNFCTag("brainz02.dev"); }},
  {"Emulate NFC", "Emulate NFC tag", emulateNFCTag},
  {"Settings", "Toggle Dark/Light", toggleTheme},
  {"Reboot", "Restart device", []() {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_YELLOW);
    tft.setTextSize(2);
    tft.drawCentreString("Rebooting...", tft.width() / 2, 40, 2);
    vibrate(100);
    delay(1000);
    ESP.restart();
  }}
};

const uint8_t menuItemCount = sizeof(menuItems) / sizeof(menuItems[0]);
int selectedItem = 0;
unsigned long lastInput = 0;
const uint16_t debounceDelay = 150;

void drawMenuPage(int index) {
  uint16_t bg = darkMode ? TFT_BLACK : TFT_WHITE;
  uint16_t fg = darkMode ? TFT_CYAN : TFT_BLUE;
  uint16_t txt = darkMode ? TFT_WHITE : TFT_BLACK;
  uint16_t info = darkMode ? TFT_LIGHTGREY : TFT_DARKGREY;

  tft.fillScreen(bg);
  tft.setTextSize(3);
  tft.setTextColor(fg);
  tft.drawCentreString(menuItems[index].label, tft.width() / 2, 30, 2);

  tft.setTextSize(2);
  tft.setTextColor(txt);
  tft.drawCentreString(menuItems[index].description, tft.width() / 2, 70, 2);

  tft.setTextSize(1);
  tft.setTextColor(info);
  String page = String(index + 1) + "/" + String(menuItemCount);
  tft.drawCentreString(page, tft.width() / 2, tft.height() - 12, 1);
}

void handleSelection() {
  tft.fillScreen(darkMode ? TFT_BLACK : TFT_WHITE);
  tft.setTextSize(2);
  tft.setTextColor(darkMode ? TFT_YELLOW : TFT_RED);
  tft.drawCentreString("Launching...", tft.width() / 2, tft.height() / 2 - 10, 2);
  vibrate(100);
  delay(500);
  menuItems[selectedItem].action();
  drawMenuPage(selectedItem);
}

void setup() {
  pinMode(VIBRATION_PIN, OUTPUT);
  pinMode(BUTTON_UP_PIN, INPUT_PULLUP);
  pinMode(BUTTON_DOWN_PIN, INPUT_PULLUP);
  pinMode(BUTTON_SELECT_PIN, INPUT_PULLUP);

  Serial.begin(115200);
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_CYAN);
  tft.setTextSize(3);
  tft.drawCentreString("Brainz02", tft.width() / 2, 40, 2);
  vibrate(100);
  delay(1000);

  setupNFC();
  drawMenuPage(selectedItem);
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastInput > debounceDelay) {
    if (digitalRead(BUTTON_UP_PIN) == LOW) {
      selectedItem = (selectedItem - 1 + menuItemCount) % menuItemCount;
      drawMenuPage(selectedItem);
      vibrate(30);
      lastInput = currentTime;
    }

    if (digitalRead(BUTTON_DOWN_PIN) == LOW) {
      selectedItem = (selectedItem + 1) % menuItemCount;
      drawMenuPage(selectedItem);
      vibrate(30);
      lastInput = currentTime;
    }

    if (digitalRead(BUTTON_SELECT_PIN) == LOW) {
      handleSelection();
      lastInput = currentTime;
    }
  }
}
