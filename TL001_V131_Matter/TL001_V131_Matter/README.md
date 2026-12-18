# Tech 49 Lab TL-001 Touch Light V1.3.1 Matter

This update brings Matter over Wi-Fi into the Touch Light firmware for the ESP32-C3. Alexa voice and app control share the same light state as the touch pad, local web interface, and optional Home Assistant MQTT. Short touch toggles the light, and holding the pad dims it. Touch control is available without Wi-Fi or Alexa.

## What changed in V1.3.1

- Added a Matter dimmable light for on/off and brightness control. Touch dimming reports the final brightness to Matter when you release the pad.
- Fixed the brief low-brightness flash on Alexa commands. Matter can send power and brightness changes separately. The firmware waits for those updates to settle and applies the resulting state together.
- Added `[MATTER / ALEXA]` serial entries showing the applied on/off state and brightness alongside the existing web and Home Assistant logs.
- Updated the web and Engineering pages to report the active Wi-Fi connection and IPv4 address. Engineering also shows the board MAC address, Matter pairing status, and manual pairing code.
- Kept the local web interface and optional MQTT discovery and control. In Matter mode they use the home Wi-Fi connection set up during commissioning. The legacy web setup mode remains available for installations without Alexa.

## Build and upload

The integrated sketch is `Touch_Light_V1_3_1.ino`. This repository folder also contains the standalone bench sketch `TL001_V131_Matter.ino`. Both define `setup()` and `loop()`, and Arduino builds all `.ino` files in a sketch folder. For the integrated build, copy the folder locally, name it `Touch_Light_V1_3_1`, and move the standalone `TL001_V131_Matter.ino` outside that folder. Open `Touch_Light_V1_3_1.ino` in Arduino IDE.

- Select **ESP32C3 Dev Module**, **USB CDC On Boot → Enabled**, and **Huge APP (3 MB No OTA/1 MB SPIFFS)** for the 4 MB module. Install **PubSubClient** if needed.
- Rev 1H uses GPIO21 for touch and GPIO4 for PWM.
- Keep **Erase All Flash Before Sketch Upload** disabled when updating a paired board to retain its saved settings.
- Open Serial Monitor at **115200 baud** with **New Line** selected. Send `matter` to enable Matter setup and reboot, `web` to return to legacy Wi-Fi setup, or `ip` to print the board's current LAN address. The `matter-reset` command clears Matter pairing. The `heap` command reports current and minimum free heap.
- Open the reported LAN address from a browser on the same network. Use **Engineering → Configure MQTT** to enter the broker settings and credentials if you use Home Assistant. Use the pairing code shown by your own unit when commissioning with Alexa.

## Bench verification

On the Rev 1H test board, the integrated firmware was uploaded and exercised with the touch pad, web interface, Alexa, and Home Assistant MQTT. Alexa voice control worked after a restart. The MQTT broker connected and the firmware published Home Assistant discovery after the broker credentials were entered. Engineering displayed the live IP address, MAC address, and pairing status.

After the brightness transition fix, repeated Alexa on/off commands logged the same saved brightness of 23/255 and the earlier brief dip to 5 was gone. Espressif's `Cluster cannot be NULL` message still appeared during some successful commands. The log does not identify the cluster involved.

This build uses development Matter credentials. Customer deployment requires appropriate Matter attestation and unique per-device commissioning credentials.

See [V1.3.1 release notes](RELEASE_NOTES_V1.3.1.md) and [upload instructions](UPLOAD_INSTRUCTIONS.md) for the original integration notes.
