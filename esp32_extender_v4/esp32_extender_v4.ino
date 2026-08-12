/*
  ESP32 WiFi Extender - v4 (max throughput tweaks)
  -----------------------------------------------------
  Requires ESP32 board core version 2.0.14
*/

#include <WiFi.h>
#include <esp_wifi.h>
#include <lwip/lwip_napt.h>
#include "lwip/priv/tcpip_priv.h"  // needed for LOCK_TCPIP_CORE / UNLOCK_TCPIP_CORE
#include <lwip/dns.h>

// ---------- CONFIG ----------
const char* ROUTER_SSID     = "Your_Home_WiFi";
const char* ROUTER_PASSWORD = "Your_Home_Password";

const char* AP_SSID     = "Extended_WiFi";
const char* AP_PASSWORD = "Your_New_Password";

IPAddress apIP(192, 168, 4, 1);
IPAddress apGateway(192, 168, 4, 1);
IPAddress apSubnet(255, 255, 255, 0);
// -----------------------------

void setup() {
  setCpuFrequencyMhz(240); // lock to fastest available clock speed

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("=== ESP32 WiFi Extender v4 (max throughput tweaks) ===");

  WiFi.mode(WIFI_MODE_APSTA);

  // Throughput tweaks: disable power-saving, force wider channel, max TX power
  WiFi.setSleep(false);
  esp_wifi_set_bandwidth(WIFI_IF_STA, WIFI_BW_HT40);
  esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_BW_HT40);
  esp_wifi_set_ps(WIFI_PS_NONE);
  esp_wifi_set_max_tx_power(78); // ~19.5dBm, max allowed on most ESP32 modules

  // Connect to router FIRST, before touching NAT
  WiFi.begin(ROUTER_SSID, ROUTER_PASSWORD);
  Serial.print("Connecting to router");

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFailed to connect to router. Stopping here.");
    return;
  }

  Serial.println("\nConnected to router!");
  Serial.print("ESP32 STA IP: ");
  Serial.println(WiFi.localIP());

  // Now start the AP
  WiFi.softAPConfig(apIP, apGateway, apSubnet);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  delay(500); // let AP fully come up before touching NAT

  Serial.print("Access Point started: ");
  Serial.println(AP_SSID);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  // Enable NAT - must hold the TCPIP core lock or it crashes with
  // "Required to lock TCPIP core functionality!"
  LOCK_TCPIP_CORE();
  ip_napt_enable(apIP, 1);
  UNLOCK_TCPIP_CORE();
  Serial.println("NAT enabled (with TCPIP core lock).");

  Serial.println("=== Setup complete ===");
}

void loop() {
  delay(3000);
  Serial.print("STA: ");
  Serial.print(WiFi.status() == WL_CONNECTED ? "connected" : "disconnected");
  Serial.print(" | AP clients: ");
  Serial.println(WiFi.softAPgetStationNum());
}