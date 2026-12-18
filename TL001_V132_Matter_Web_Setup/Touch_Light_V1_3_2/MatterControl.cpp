#include "MatterControl.h"

#if defined(CONFIG_IDF_TARGET_ESP32C3) && ARDUINO_USB_CDC_ON_BOOT
#include <Matter.h>
#include <Preferences.h>
#include <WiFi.h>
#include "StationNetwork.h"
#include <cstring>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

namespace {
struct LightState {
  bool on;
  uint8_t level;
};

MatterDimmableLight matterLight;
QueueHandle_t pending = nullptr;
bool running = false;
LightState nextState{};
bool settling = false;
uint32_t firstUpdateAt = 0;
uint32_t lastUpdateAt = 0;
constexpr uint32_t settleMs = 120;
constexpr uint32_t maxSettleMs = 250;
uint32_t lastStatusAt = 0;
IPAddress lastAddress;

uint8_t toMatter(uint8_t level) {
  const unsigned scaled = (unsigned(level) * 254 + 127) / 255;
  return scaled ? scaled : 1;
}

void printStationAddress() {
  const IPAddress address = stationIPv4();
  if (address == IPAddress()) {
    Serial.println("No IPv4 address on the Wi-Fi station interface.");
    return;
  }
  Serial.print("Web control: http://");
  Serial.println(address);
}

void switchMode(bool enable) {
  if (matterControlSaveMode(enable)) {
    Serial.println("Wi-Fi setup mode saved. Restarting.");
    ESP.restart();
  } else {
    Serial.println("Unable to save Wi-Fi setup mode.");
  }
}
} // namespace

bool matterControlSaveMode(bool enabled) {
  Preferences prefs;
  if (!prefs.begin("tech49matter", false)) return false;
  const bool saved = prefs.putBool("enabled", enabled) == 1;
  prefs.end();
  return saved;
}

bool matterControlPaired() {
  return running && Matter.isDeviceCommissioned();
}

bool matterControlBegin(bool on, uint8_t brightness) {
  Preferences prefs;
  bool enabled = false;
  if (prefs.begin("tech49matter", true)) {
    enabled = prefs.getBool("enabled", false);
    prefs.end();
  }

  Serial.println("USB setup commands: matter | web | matter-reset | heap | ip");
  if (!enabled) return false;
  pending = xQueueCreate(1, sizeof(LightState));
  if (!pending || !matterLight.begin(on, toMatter(brightness))) {
    Serial.println("Matter initialization failed. Starting web setup mode.");
    return false;
  }
  matterLight.onChange([](bool power, uint8_t level) {
    const LightState state{power, level};
    return xQueueOverwrite(pending, &state) == pdPASS;
  });
  Matter.begin();
  running = true;
  lastStatusAt = millis() - 10000;
  return true;
}

bool matterControlRead(bool &on, uint8_t &brightness) {
  if (!running) return false;
  const uint32_t now = millis();
  LightState update;
  if (xQueueReceive(pending, &update, 0) == pdPASS) {
    if (!settling) firstUpdateAt = now;
    nextState = update;
    lastUpdateAt = now;
    settling = true;
  }
  // Matter can update power and level separately within one transition.
  if (!settling || (now - lastUpdateAt < settleMs && now - firstUpdateAt < maxSettleMs)) {
    return false;
  }
  settling = false;
  on = nextState.on;
  const uint8_t level = constrain(nextState.level, uint8_t(1), uint8_t(254));
  brightness = (unsigned(level) * 255 + 127) / 254;
  return true;
}

void matterControlPublish(bool on, uint8_t brightness) {
  if (!running) return;
  settling = false;
  matterLight.setBrightness(toMatter(brightness));
  matterLight.setOnOff(on);
}

const char *matterControlStatus() {
  if (!running) return "Disabled";
  return Matter.isDeviceCommissioned() ? "Paired" : "Waiting for pairing";
}

String matterControlPairingCode() {
  if (!running) return String();
  return Matter.getManualPairingCode();
}

void matterControlLoop() {
  static char command[24];
  static size_t length = 0;
  static bool overflow = false;
  while (Serial.available()) {
    const int ch = Serial.read();
    if (ch == '\r' || ch == '\n') {
      command[length] = '\0';
      if (!overflow && strcmp(command, "matter") == 0) switchMode(true);
      if (!overflow && strcmp(command, "web") == 0) switchMode(false);
      if (!overflow && (strcmp(command, "ip") == 0 || strcmp(command, "IP") == 0)) {
        printStationAddress();
      }
      if (!overflow && strcmp(command, "heap") == 0) {
        Serial.printf("Free heap: %u bytes, minimum since boot: %u bytes\n",
                      unsigned(ESP.getFreeHeap()), unsigned(ESP.getMinFreeHeap()));
      }
      if (!overflow && strcmp(command, "matter-reset") == 0 && running) {
        Serial.println("Clearing Matter pairing.");
        Matter.decommission();
      }
      length = 0;
      overflow = false;
    } else if (length < sizeof(command) - 1) {
      command[length++] = char(ch);
    } else {
      overflow = true;
    }
  }
  if (!running || millis() - lastStatusAt < 10000) return;
  lastStatusAt = millis();
  if (!Matter.isDeviceCommissioned()) {
    Serial.print("Matter manual pairing code: ");
    Serial.println(Matter.getManualPairingCode());
  }
  const IPAddress address = stationIPv4();
  if (address != IPAddress()) {
    if (address != lastAddress) {
      lastAddress = address;
      Serial.print("Web control: http://");
      Serial.println(address);
    }
  } else {
    lastAddress = IPAddress();
  }
}
#else
bool matterControlBegin(bool, uint8_t) { return false; }
bool matterControlRead(bool &, uint8_t &) { return false; }
void matterControlPublish(bool, uint8_t) {}
void matterControlLoop() {}
bool matterControlSaveMode(bool) { return false; }
bool matterControlPaired() { return false; }
const char *matterControlStatus() { return "Unavailable"; }
String matterControlPairingCode() { return String(); }
#endif
