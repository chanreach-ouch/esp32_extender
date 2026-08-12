/*
  ESP32 WiFi Extender - Step 1: STA + AP WITHOUT NAT
  ----------------------------------------------------
  This version removes the NAT/NAPT code that was causing a crash loop.
  Goal right now: confirm the ESP32 can connect to your router (STA)
  AND broadcast its own network (AP) at the same time, without crashing.

  Internet forwarding (NAT) will be added back in a later step once
  this base is confirmed stable.
*/

#include <WiFi.h>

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
  Serial.println("=== ESP32 WiFi Extender (no NAT, test build) ===");

  WiFi.mode(WIFI_MODE_APSTA);

  // Start AP first (this part rarely fails)
  WiFi.softAPConfig(apIP, apGateway, apSubnet);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.print("Access Point started: ");
  Serial.println(AP_SSID);
  Serial.print("AP IP: ");
  Serial.println(WiFi.softAPIP());

  // Now connect to router as STA
  WiFi.begin(ROUTER_SSID, ROUTER_PASSWORD);
  Serial.print("Connecting to router");

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected to router!");
    Serial.print("ESP32 STA IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to router. Check SSID/password.");
  }

  Serial.println("=== Setup complete (no NAT yet) ===");
}

void loop() {
  delay(2000);
  Serial.print("Status check - STA: ");
  Serial.print(WiFi.status() == WL_CONNECTED ? "connected" : "disconnected");
  Serial.print(" | AP clients: ");
  Serial.println(WiFi.softAPgetStationNum());
}
