/*
  ESP32 WiFi Extender - v3 with corrected NAT syntax
  -----------------------------------------------------
  IMPORTANT: Requires ESP32 board core version 2.0.14
*/

#include <WiFi.h>
#include <lwip/lwip_napt.h>
#include "lwip/priv/tcpip_priv.h"  // needed for LOCK_TCPIP_CORE / UNLOCK_TCPIP_CORE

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
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("=== ESP32 WiFi Extender v3 (with NAT) ===");

  WiFi.mode(WIFI_MODE_APSTA);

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

  WiFi.softAPConfig(apIP, apGateway, apSubnet);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  delay(500);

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