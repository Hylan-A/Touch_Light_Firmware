#pragma once
#include <Arduino.h>

bool matterControlBegin(bool on, uint8_t brightness);
bool matterControlRead(bool &on, uint8_t &brightness);
void matterControlPublish(bool on, uint8_t brightness);
void matterControlLoop();

const char *matterControlStatus();
String matterControlPairingCode();
