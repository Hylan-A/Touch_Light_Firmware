# TL-001 V1.3.2 upload and Alexa setup

1. Extract the ZIP to a fresh directory and open `Touch_Light_V1_3_2/Touch_Light_V1_3_2.ino`. Keep the supporting files in that folder.
2. Select ESP32C3 Dev Module, USB CDC On Boot Enabled, and Huge APP (3 MB No OTA/1 MB SPIFFS) for a 4 MB module. Install PubSubClient if needed. The prior bench build used Arduino-ESP32 3.3.12.
3. Check `BOARD_ID` in `FirmwareIdentity.cpp` before flashing a different unit. Keep Erase All Flash Before Sketch Upload disabled to preserve stored settings on an existing unit. Click Verify, then Upload.
4. From the lamp's web page, open Engineering. Have the unit's Direct Wi-Fi password handy. Use **Setup Wi-Fi label → Show setup information** if needed.
5. Select **Enable Matter / Alexa** and hold the lamp's touch pad for four seconds when prompted. The lamp saves the mode and restarts.
6. For an unpaired lamp, join the lamp's password-protected Direct Wi-Fi. Open `http://192.168.4.1/diagnostics` and write down the pairing code. Rejoin your home Wi-Fi, then enter the code in the Alexa app's Matter setup. The lamp closes Direct Wi-Fi after Matter commissioning and a station IPv4 address are available. Reopen the lamp page using its home-network address.
7. Verify touch, web and Alexa on/off and dimming, plus Home Assistant MQTT if enabled. Power-cycle the lamp and try Alexa again. If the lamp was already paired, try its existing Alexa entry first.

USB recovery commands are available at 115200 baud with New Line selected. Send `web` to switch back to legacy Wi-Fi setup, `ip` for the current station IPv4 address, or `matter-reset` to clear Matter pairing while Matter is running. This is a bench build with development Matter credentials.
