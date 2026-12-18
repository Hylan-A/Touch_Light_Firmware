#pragma once
#include <Arduino.h>
#include <esp_netif.h>
#include <esp_wifi.h>

// Read the ESP-IDF station whether Matter or Arduino initialized Wi-Fi.
inline IPAddress stationIPv4() {
  esp_netif_t *station = esp_netif_get_handle_from_ifkey("WIFI_STA_DEF");
  esp_netif_ip_info_t info{};
  if (!station || !esp_netif_is_netif_up(station) ||
      esp_netif_get_ip_info(station, &info) != ESP_OK) return IPAddress();
  return IPAddress(info.ip.addr);
}

inline int stationRssi() {
  wifi_ap_record_t accessPoint{};
  return esp_wifi_sta_get_ap_info(&accessPoint) == ESP_OK ? accessPoint.rssi : 0;
}

inline String stationMac() {
  uint8_t mac[6]{};
  if (esp_wifi_get_mac(WIFI_IF_STA, mac) != ESP_OK) return "Unavailable";
  char address[18];
  snprintf(address, sizeof(address), "%02X:%02X:%02X:%02X:%02X:%02X",
           unsigned(mac[0]), unsigned(mac[1]), unsigned(mac[2]),
           unsigned(mac[3]), unsigned(mac[4]), unsigned(mac[5]));
  return address;
}
