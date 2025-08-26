#include "subghz_module.h"
#include <ELECHOUSE_CC1101_SRC_DRV.h>

void setupSubGHz() {
  Serial.println("Initializing SubGHz Logger (CC1101)...");

  if (ELECHOUSE_cc1101.getCC1101()) {
    Serial.println("CC1101 module detected.");
  } else {
    Serial.println("CC1101 not found. Check wiring.");
    return;
  }

  ELECHOUSE_cc1101.Init();
  ELECHOUSE_cc1101.setMHZ(433.92); // Change this to your liking 
  ELECHOUSE_cc1101.SetRx();        
  Serial.println("SubGHz logging ready at 433.92 MHz.");
}

void captureSubGHz() {
  if (ELECHOUSE_cc1101.CheckRxFifo()) {
    byte buffer[64];
    byte length = ELECHOUSE_cc1101.ReceiveData(buffer);

    Serial.print("SubGHz RX [");
    Serial.print(length);
    Serial.print(" bytes]: ");

    for (int i = 0; i < length; i++) {
      if (buffer[i] < 0x10) Serial.print("0");
      Serial.print(buffer[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
  }
}
