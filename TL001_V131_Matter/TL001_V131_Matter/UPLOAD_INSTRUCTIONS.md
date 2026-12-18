# TL-001 V1.3.1 integration test

1. Extract the ZIP and open Touch_Light_V1_3_1.ino in Arduino IDE.
2. Install PubSubClient if it is missing. Use your working ESP32 board package
   and select ESP32C3 Dev Module, USB CDC On Boot Enabled, and Huge APP
   (3 MB No OTA/1 MB SPIFFS) for the 4 MB C3.
3. Use Verify first. Flash only the tested board initially. Keep Erase All
   Flash Before Sketch Upload disabled to retain settings and Matter pairing.
4. In Serial Monitor at 115200 with New Line selected, send `matter`.
   The board saves that setup mode and restarts. If still commissioned from
   the bench sketch, try the existing Alexa device first. If it cannot
   reconnect, remove the stale Alexa device entry, send `matter-reset`, and
   pair with the code printed in Serial Monitor.
5. The monitor prints the LAN IP for the web page after Wi-Fi connects. Open
   that IP from a device on the same LAN. Use the existing MQTT settings page
   to set the broker if needed. MQTT is optional.
6. Test Alexa, touch, web and MQTT in both directions, then power-cycle.
   With all services active, send `heap` for current and minimum free heap.

`web` switches back to the legacy Wi-Fi setup mode and restarts. The existing
setup AP and 8-second touch-at-boot reset apply in that mode. When Matter
owns Wi-Fi, Alexa handles network setup and the web interface uses the
router-assigned IP. `matter-reset` clears the Matter fabric for re-pairing.
The firmware starts in legacy setup mode until you select Matter over USB.

This build uses the same development Matter credentials as the bench sketch.
The combined firmware has not been compiled for the target or flashed as
part of this handoff. Bench pairing was verified by the owner on the separate
Matter sketch. Use the combined firmware as a test build.

Send `ip` with New Line selected to print the current station IPv4 address.
