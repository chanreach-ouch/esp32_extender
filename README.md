# ESP32 WiFi Extender

A DIY WiFi range extender built on an ESP32. It connects to your main router as a client (STA) and broadcasts its own network (AP), forwarding internet traffic using NAT.

```
Main Router  <-- STA -->  ESP32  <-- AP -->  Phone / Laptop
```

## Requirements
- **Hardware:** ESP32-WROOM-32 DevKit (and CP210x USB driver).
- **Software:** Arduino IDE.
- **CRITICAL:** You must install **ESP32 board package version 2.0.14** (newer 3.x versions crash with NAT enabled).

## Installation

1. In Arduino IDE, add the ESP32 boards manager URL and install version **2.0.14**.
2. Open `esp32_extender_v4.ino` and configure your credentials:
   ```cpp
   const char* ROUTER_SSID     = "Your_Home_WiFi";
   const char* ROUTER_PASSWORD = "Your_Home_Password";

   const char* AP_SSID     = "Extended_WiFi";
   const char* AP_PASSWORD = "Your_New_Password";
   ```
3. Connect your board, select the COM port, and **Upload** the code.
4. Verify the connection in the Serial Monitor (`115200` baud).
5. Connect your devices to the new `Extended_WiFi` network. 
   *(Note: iPhone users may need to manually set DNS to `8.8.8.8` in WiFi settings if pages won't load).*

## Performance & Versions

- **Current Version (v4):** Tuned for maximum throughput (~5 Mbps) by locking CPU to 240MHz, disabling power-save, forcing 40MHz channel, and maxing TX power.
- **Limitations:** The ESP32 shares a single 2.4GHz radio for both STA and AP duties. It is great for basic browsing and messaging, but cannot replace a dedicated commercial extender for heavy tasks like HD streaming.
