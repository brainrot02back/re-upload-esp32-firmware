#include "nfc_module.h"
#include <Wire.h>
#include <Adafruit_PN532.h>
#include <Preferences.h>

#define SDA_PIN 21
#define SCL_PIN 22

Adafruit_PN532 nfc(SDA_PIN, SCL_PIN);
Preferences preferences;

void setupNFC() {
    Serial.begin(115200);
    Serial.println("[NFC] Initializing...");
    nfc.begin();
    uint32_t version = nfc.getFirmwareVersion();
    if (!version) {
        Serial.println("[NFC] No PN532 detected!");
        return;
    }
    nfc.SAMConfig();
    Serial.println("[NFC] Ready. Place a tag.");
}

void scanNFCTag() {
    uint8_t uid[7];
    uint8_t uidLength;
    if (nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength)) {
        Serial.print("[NFC] Tag UID: ");
        for (int i = 0; i < uidLength; i++) {
            Serial.printf("%02X ", uid[i]);
        }
        Serial.println();
        storeTagData(uid, uidLength);
    } else {
        Serial.println("[NFC] No tag detected.");
    }
}

void storeTagData(uint8_t* uid, uint8_t uidLength) {
    preferences.begin("nfc_tags", true);
    for (uint8_t i = 0; i < uidLength; i++) {
        preferences.putUInt("uid" + String(i), uid[i]);
    }
    preferences.putUInt("uidLength", uidLength);
    preferences.end();
    Serial.println("[NFC] Tag data stored locally.");
}

void emulateNFCTag() {
    Serial.println("[NFC] Starting tag emulation...");
    uint8_t uid[7];
    uint8_t uidLength;

    preferences.begin("nfc_tags", true);
    uidLength = preferences.getUInt("uidLength", 0);
    for (uint8_t i = 0; i < uidLength; i++) {
        uid[i] = preferences.getUInt("uid" + String(i), 0);
    }
    preferences.end();

    const int maxAttempts = 5;
    int attempt = 0;

    while (attempt < maxAttempts) {
        if (!nfc.setPassiveActivationRetries(0x01)) {
            attempt++;
            delay(500);
            continue;
        }

        if (!nfc.activateTargetID(PN532_MIFARE_ISO14443A, uid, uidLength)) {
            attempt++;
            delay(500);
            continue;
        }

        Serial.println("[NFC] Tag emulation started. Place the PN532 near an NFC reader.");
        return;
    }

    Serial.println("[NFC] Tag emulation failed after multiple attempts.");
}

void loop() {
    setupNFC();
    delay(1000);
    scanNFCTag();
    delay(1000);
    emulateNFCTag();
    delay(1000);
}
