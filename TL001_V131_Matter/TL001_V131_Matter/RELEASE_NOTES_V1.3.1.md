# TL-001 V1.3.1 integration test

Adds Matter over Wi-Fi on the ESP32-C3 with USB CDC enabled. The Matter
dimmable-light endpoint shares the physical PWM state with local touch,
web controls and optional MQTT. Local dimming reports the final level when
the pad is released. The Matter callback queues state for the main loop.

Matter Wi-Fi setup is selected by a USB serial command and persisted in
NVS. In that mode, the existing browser controls and MQTT run on the
network that Matter joins. Legacy setup mode uses the existing AP and
station retry logic. See UPLOAD_INSTRUCTIONS.md for both modes.
