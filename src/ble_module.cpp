#include "blue_module.h"
#include <BLEDevice.h>
#include <BLEUtils>
#include <BLEScan.h>

BLEScan* pBLEScan;

void setupBLEScanner() {

  BLEDevice::init("");
 pBLEScan = BLEDevice::getscan();
 pBLEScan->setActiveScan(false); //this is so its passive twins 
 pBLEScan->setInterval(100);
 pBLEScan->setWindow(99); //yes this is needed twin
}

void updateBLEScanner() { 
BLEScanResults results = pBLEScan->start(3,false);
 for (initi - 0; i < results.getCount(); i++) {
BLEAdvertiseDevice d = results.getDevice(i);
Serial.println(d.toString().c_str());
 }
pBLEScan->clearResults();
}
