#include <Arduino.h>
#include <Matter.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

#if !defined(CONFIG_IDF_TARGET_ESP32C3) || !ARDUINO_USB_CDC_ON_BOOT
#error Select ESP32C3 Dev Module and enable USB CDC On Boot. GPIO21 is the touch input.
#endif

constexpr uint8_t touchPin = 21;
constexpr uint8_t pwmPin = 4;
constexpr uint8_t minLevel = 5;
constexpr uint8_t maxLevel = 254;
constexpr uint32_t debounceMs = 75;
constexpr uint32_t holdMs = 1000;
constexpr uint32_t rampMs = 20;

struct LightState {
  bool on;
  uint8_t level;
};

MatterDimmableLight light;
QueueHandle_t requests = nullptr;
LightState state{false, 179};
bool matterReady = false;
bool rampUp = false;

void applyOutput() {
  const unsigned duty = (unsigned(state.level) * 255 + 127) / 254;
  ledcWrite(pwmPin, state.on ? duty : 0);
}

void reportTouchState() {
  if (matterReady) {
    light.setBrightness(state.level);
    light.setOnOff(state.on);
  }
}

void setup() {
  pinMode(touchPin, INPUT_PULLUP);
  pinMode(pwmPin, OUTPUT);
  digitalWrite(pwmPin, LOW);
  Serial.begin(115200);

  if (!ledcAttach(pwmPin, 1000, 8)) {
    Serial.println("PWM initialization failed.");
    return;
  }
  applyOutput();

  // Holding touch at startup resets Matter pairing on a commissioned unit.
  const bool resetPairing = digitalRead(touchPin) == LOW;
  delay(250);
  requests = xQueueCreate(1, sizeof(LightState));
  if (!requests || !light.begin(state.on, state.level)) {
    Serial.println("Matter endpoint initialization failed. Touch control is available.");
    return;
  }

  light.onChange([](bool on, uint8_t level) {
    const LightState request{on, level < minLevel ? minLevel : (level > maxLevel ? maxLevel : level)};
    return xQueueOverwrite(requests, &request) == pdPASS;
  });

  Matter.begin();
  matterReady = true;

  if (resetPairing && digitalRead(touchPin) == LOW && Matter.isDeviceCommissioned()) {
    Serial.println("Clearing Matter pairing. Release touch before restarting.");
    Matter.decommission();
  }
}

void loop() {
  static bool rawTouch = false;
  static bool pressed = false;
  static bool ramping = false;
  static bool ignoreBootTouch = digitalRead(touchPin) == LOW;
  static uint32_t rawSince = millis();
  static uint32_t pressedSince = 0;
  static uint32_t lastRamp = 0;
  static uint32_t lastPairingPrint = millis() - 10000;

  LightState request;
  if (matterReady && xQueueReceive(requests, &request, 0) == pdPASS) {
    state = request;
    applyOutput();
  }

  const uint32_t now = millis();
  if (matterReady && !Matter.isDeviceCommissioned() && now - lastPairingPrint >= 10000) {
    lastPairingPrint = now;
    Serial.print("Matter manual pairing code: ");
    Serial.println(Matter.getManualPairingCode());
  }

  const bool touched = digitalRead(touchPin) == LOW;
  if (touched != rawTouch) {
    rawTouch = touched;
    rawSince = now;
  }

  if (ignoreBootTouch) {
    if (!rawTouch && now - rawSince >= debounceMs) ignoreBootTouch = false;
    delay(1);
    return;
  }

  if (rawTouch != pressed && now - rawSince >= debounceMs) {
    pressed = rawTouch;
    if (pressed) {
      pressedSince = now;
      ramping = false;
    } else {
      if (!ramping) state.on = !state.on;
      applyOutput();
      reportTouchState();
      ramping = false;
    }
  }

  if (pressed && now - pressedSince >= holdMs && now - lastRamp >= rampMs) {
    ramping = true;
    state.on = true;
    lastRamp = now;
    if (state.level <= minLevel) rampUp = true;
    if (state.level >= maxLevel) rampUp = false;
    state.level += rampUp ? 1 : -1;
    applyOutput();
  }
  delay(1);
}
