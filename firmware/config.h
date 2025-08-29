/*
 * Smart Doorbell Configuration File
 * Update these values before uploading to ESP32-CAM
 */

#ifndef CONFIG_H
#define CONFIG_H

// ============================================================================
// WIFI CONFIGURATION
// ============================================================================

// Replace with your WiFi credentials
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ============================================================================
// TELEGRAM BOT CONFIGURATION
// ============================================================================

// Replace with your Telegram Bot Token (from @BotFather)
#define TELEGRAM_BOT_TOKEN "YOUR_BOT_TOKEN_HERE"

// Replace with your Chat ID (your Telegram user ID)
#define TELEGRAM_CHAT_ID "YOUR_CHAT_ID_HERE"

// ============================================================================
// HARDWARE CONFIGURATION
// ============================================================================

// Pin assignments
#define DOORBELL_BUTTON_PIN 2    // GPIO 2 - Doorbell button input
#define FLASH_LED_PIN 4          // GPIO 4 - Camera flash LED
#define STATUS_LED_PIN 12        // GPIO 12 - Status indicator LED

// ============================================================================
// CAMERA CONFIGURATION
// ============================================================================

// Camera pin definitions for ESP32-CAM (AI Thinker)
#define CAMERA_PWDN_GPIO_NUM     32
#define CAMERA_RESET_GPIO_NUM    22
#define CAMERA_XCLK_GPIO_NUM     0
#define CAMERA_SIOD_GPIO_NUM     26
#define CAMERA_SIOC_GPIO_NUM     27
#define CAMERA_Y9_GPIO_NUM       35
#define CAMERA_Y8_GPIO_NUM       34
#define CAMERA_Y7_GPIO_NUM       39
#define CAMERA_Y6_GPIO_NUM       36
#define CAMERA_Y5_GPIO_NUM       21
#define CAMERA_Y4_GPIO_NUM       19
#define CAMERA_Y3_GPIO_NUM       18
#define CAMERA_Y2_GPIO_NUM       5
#define CAMERA_VSYNC_GPIO_NUM    25
#define CAMERA_HREF_GPIO_NUM     23
#define CAMERA_PCLK_GPIO_NUM     33

// ============================================================================
// SYSTEM CONFIGURATION
// ============================================================================

// Debug mode (uncomment to enable debug messages)
// #define DEBUG_MODE

// Button debounce time in milliseconds
#define BUTTON_DEBOUNCE_MS 200

// Flash LED duration in milliseconds
#define FLASH_DURATION_MS 100

// WiFi connection timeout in seconds
#define WIFI_TIMEOUT_SECONDS 10

// ============================================================================
// WEB SERVER CONFIGURATION
// ============================================================================

// Web server port
#define WEB_SERVER_PORT 80

// Stream server port
#define STREAM_SERVER_PORT 81

// Maximum URI handlers
#define MAX_URI_HANDLERS 16

// ============================================================================
// TELEGRAM MESSAGE TEMPLATES
// ============================================================================

#define TELEGRAM_STARTUP_MESSAGE "🚪 Smart Doorbell System is now ONLINE!\n📍 IP: "
#define TELEGRAM_DOORBELL_MESSAGE "🚨 Doorbell Alert: Someone is at your door!\n📸 Image captured at: "
#define TELEGRAM_IP_MESSAGE "\n📍 IP: "

#endif // CONFIG_H
