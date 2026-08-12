# ESP32 WiFi Extender v4

This project turns your ESP32 into a WiFi repeater (extender) using Network Address Translation (NAT). It connects to your existing WiFi network as a station (STA) and broadcasts a new WiFi network as an Access Point (AP), extending your WiFi coverage.

## What's new in v4?

Version 4 introduces several tweaks to maximize throughput and performance:
- **Maximum CPU Speed**: Locks the ESP32 CPU frequency to 240MHz.
- **Disabled Power Saving**: Disables WiFi power saving (`WIFI_PS_NONE`) to reduce latency.
- **Wider Bandwidth**: Forces HT40 (40MHz bandwidth) on both the STA and AP interfaces to allow higher data rates.
- **Max TX Power**: Sets the maximum transmission power to ~19.5dBm for better range.

## Prerequisites

- An ESP32 development board.
- Arduino IDE installed.
- **ESP32 board core version 2.0.14** installed in the Arduino IDE (required for the specific NAT implementation used).

## How to use

1. Open the `esp32_extender_v4.ino` file in the Arduino IDE.
2. Update the **Configuration** section with your details:
   ```cpp
   // ---------- CONFIG ----------
   const char* ROUTER_SSID     = "Your_Home_WiFi";       // Your existing WiFi name
   const char* ROUTER_PASSWORD = "Your_Home_Password";   // Your existing WiFi password
   
   const char* AP_SSID     = "Extended_WiFi";            // The new WiFi name you want to broadcast
   const char* AP_PASSWORD = "Your_New_Password";        // Password for the new WiFi (MUST be at least 8 characters)
   // -----------------------------
   ```
3. Connect your ESP32 to your computer via USB.
4. Select your ESP32 board and the correct COM port in the Arduino IDE under **Tools** > **Board** and **Tools** > **Port**.
5. Click **Upload** to compile and flash the code to your ESP32.
6. Once uploaded, you can open the **Serial Monitor** (set baud rate to `115200`) to see the connection status. It should connect to your router and start the Access Point.
7. On your phone or computer, connect to the new `AP_SSID` using the `AP_PASSWORD` you configured.

You now have extended WiFi coverage!
