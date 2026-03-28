#ifndef CONFIG_H
#define CONFIG_H

#include <WiFi.h>

// --- WiFi Credentials ---
const char *ssid = "YOUR_WIFI_SSID";
const char *password = "YOUR_WIFI_PASSWORD";

// --- ESP32 Static IP Configuration ---
IPAddress local_IP(192, 168, 1, 100); 
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);

// --- Shelly Devices IP Addresses ---
const char *shelly_ips[] = {
    "192.168.1.10", // shutter 1
    "192.168.1.11", // shutter 2
    "192.168.1.12", // shutter 3
    "192.168.1.13", // shutter 4
    "192.168.1.14", // shutter 5
    "192.168.1.15"  // shutter 6
};

#endif // CONFIG_H
