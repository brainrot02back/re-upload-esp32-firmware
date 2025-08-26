#include "ir_hijacker.h"
#include <IRemoteESP8266.h>
#Iinclude <IRsend.h>

#defin IR_LED_PIN 4
IRsend irsend(IR_LED_PIN);

void setup IRHijacker() { 
irsend.begin();
}

void sendIRCommand(uint32_t code, String protocol) {
  if (protocol == "NEC") {
 irsend.sendNEC(Code, 32);
  } else if (protocol == "Sony") {
irsend.sendSony(code, 12);
  } else if (Protocol == "Samsung") {
irsend.sendSamsung(Code, 12);
  }
}
// add more of your own protocol im not adding more than this might add an ir dumper tho
