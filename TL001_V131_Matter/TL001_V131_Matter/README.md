# TL-001 Matter bench firmware

This standalone sketch targets the ESP32-C3 Super Mini wiring used by TL-001.
GPIO21 is the active-low touch input. GPIO4 drives 8-bit PWM at 1 kHz.
A short touch toggles the light. Holding for one second starts dimming.
The light starts off at boot. Local touch is available without pairing.
This prototype includes touch and Matter controls. The universal firmware
provides the AP, web interface, MQTT, and Home Assistant integration.

## Build and flash one bench unit

1. Open TL001-Matter.ino in Arduino IDE with Espressif's esp32 board package 3.3.7.
2. Select ESP32C3 Dev Module. Enable USB CDC On Boot because GPIO21 is also
   the default UART TX on the chip. Verify the module's flash capacity.
3. For a 4 MB module, select Huge APP (3 MB No OTA/1 MB SPIFFS).
4. Click Verify. On a freshly built or expendable bench board, enable Erase All
   Flash Before Sketch Upload for the first upload. This erases saved settings.
5. Open Serial Monitor at 115200. The sketch prints its Matter setup code
   periodically while unpaired. Use the Alexa app's Matter device setup with
   a compatible Echo and 2.4 GHz Wi-Fi. Commission one prototype at a time.

## Bench checks

- Before pairing, verify short-touch toggle and hold-to-dim.
- After pairing, test Alexa on/off and 25%, 50%, and 100% brightness.
- Toggle and dim by touch and check the Alexa app after releasing the pad.
- Power cycle and verify Alexa reconnects. Check that touch works with Wi-Fi off.
- To clear pairing, hold the touch pad while powering up a commissioned unit,
  then release it. Remove the old entry in the Alexa app before pairing again.

This sketch uses the Arduino core's development commissioning credentials.
Alexa acceptance of those credentials must be verified on the bench.
Customer deployment requires appropriate Matter attestation and unique
per-device commissioning credentials. No ESP32-C3 target build or hardware
commissioning was performed for this handoff.
