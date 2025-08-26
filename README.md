
# Brainz02 esp32 firmware base highly unfinished

This is a safe starter version of of my esp32 firmware built for the LilyGO T-Embed.

## Features
- Dark Theme UI (TFT)
- Vibration feedback
- Rotary encoder navigation
- SPIFFS filesystem for payloads
- Safe-mode startup (no auto-attacks)

## Modules Included
- ✅ Wi-Fi scanner (no deauth)
- ✅ BLE passive scanner
- ✅ RFID reader (no spoof)
- ✅ SubGHz passive logging
- ✅ IR screen demo (non-malicious)

## How to Flash
1. Install PlatformIO
2. Connect T-Embed via USB
3. Run: `pio run -t upload && pio run -t uploadfs`

## Customize
Use `/src/` to add tools.
Use `/data/` to preload payload files (handshakes, IR, USB scripts, etc).
update the source  

ill probably update this base later on no i did not write the readme i dont have time for that
