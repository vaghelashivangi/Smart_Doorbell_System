/*
 * Smart Doorbell Security System
 * ESP32-CAM with Telegram Notifications and Live Streaming
 * 
 * Features:
 * - Image capture on doorbell press
 * - Telegram bot notifications with images
 * - Live video streaming via web server
 * - WiFi connectivity
 * 
 * Hardware: ESP32-CAM (OV2640 camera)
 * Author: Embedded IoT Engineer
 * Date: 2024
 */

#include "esp_camera.h"
#include "esp_timer.h"
#include "img_converters.h"
#include "Arduino.h"
#include "fb_gfx.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"
#include "esp_http_server.h"
#include "WiFi.h"
#include "HTTPClient.h"
#include "UniversalTelegramBot.h"
#include "ArduinoJson.h"

// ============================================================================
// CONFIGURATION SECTION - UPDATE THESE VALUES
// ============================================================================

// WiFi Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Telegram Bot Configuration
#define BOT_TOKEN "YOUR_BOT_TOKEN_HERE"
#define CHAT_ID "YOUR_CHAT_ID_HERE"

// Pin Configuration
#define DOORBELL_PIN 2      // GPIO 2 - Doorbell button
#define FLASH_LED_PIN 4     // GPIO 4 - Flash LED
#define STATUS_LED_PIN 12   // GPIO 12 - Status LED (optional)

// Camera Configuration
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    22
#define XCLK_GPIO_NUM     0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM       5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     33

// Debug Mode (uncomment to enable debug messages)
// #define DEBUG_MODE

// ============================================================================
// GLOBAL VARIABLES
// ============================================================================

WiFiClientSecure client;
UniversalTelegramBot bot(BOT_TOKEN, client);
httpd_handle_t stream_httpd = NULL;
httpd_handle_t camera_httpd = NULL;

// Doorbell state variables
bool doorbellPressed = false;
bool lastDoorbellState = false;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 200; // 200ms debounce

// Image capture variables
camera_fb_t * fb = NULL;
size_t fb_len = 0;
uint8_t *fb_buffer;
bool captureInProgress = false;

// ============================================================================
// FUNCTION DECLARATIONS
// ============================================================================

void setupCamera();
void setupWiFi();
void setupTelegram();
void setupWebServer();
void handleDoorbell();
void captureAndSendImage();
bool sendTelegramPhoto();
void sendTelegramMessage(String message);
void handleRoot(httpd_req_t *req);
void handleStream(httpd_req_t *req);
void handleCapture(httpd_req_t *req);
void handleStatus(httpd_req_t *req);
static esp_err_t stream_handler(httpd_req_t *req);
static esp_err_t capture_handler(httpd_req_t *req);
static esp_err_t status_handler(httpd_req_t *req);

// ============================================================================
// SETUP FUNCTION
// ============================================================================

void setup() {
  // Disable brownout detector for stable operation
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
  
  // Initialize Serial communication
  Serial.begin(115200);
  Serial.println();
  Serial.println("🚪 Smart Doorbell Security System Starting...");
  
  // Initialize GPIO pins
  pinMode(DOORBELL_PIN, INPUT_PULLUP);
  pinMode(FLASH_LED_PIN, OUTPUT);
  pinMode(STATUS_LED_PIN, OUTPUT);
  
  // Turn off LEDs initially
  digitalWrite(FLASH_LED_PIN, LOW);
  digitalWrite(STATUS_LED_PIN, LOW);
  
  // Setup camera
  Serial.println("📷 Initializing camera...");
  setupCamera();
  
  // Setup WiFi
  Serial.println("📡 Connecting to WiFi...");
  setupWiFi();
  
  // Setup Telegram bot
  Serial.println("🤖 Setting up Telegram bot...");
  setupTelegram();
  
  // Setup web server
  Serial.println("🌐 Starting web server...");
  setupWebServer();
  
  // Send startup notification
  sendTelegramMessage("🚪 Smart Doorbell System is now ONLINE!\n📍 IP: " + WiFi.localIP().toString());
  
  Serial.println("✅ System initialization complete!");
  Serial.println("🌐 Web server: http://" + WiFi.localIP().toString());
  Serial.println("📱 Telegram notifications: ENABLED");
  Serial.println("🔔 Doorbell monitoring: ACTIVE");
}

// ============================================================================
// MAIN LOOP
// ============================================================================

void loop() {
  // Handle doorbell button
  handleDoorbell();
  
  // Handle Telegram bot updates
  bot.handleNewMessages();
  
  // Small delay to prevent watchdog issues
  delay(10);
}

// ============================================================================
// CAMERA SETUP
// ============================================================================

void setupCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  
  // PSRAM IC required for UXGA resolution and high JPEG quality
  if(psramFound()){
    config.frame_size = FRAMESIZE_UXGA;
    config.jpeg_quality = 10;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  // Initialize camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("❌ Camera init failed with error 0x%x", err);
    return;
  }
  
  Serial.println("✅ Camera initialized successfully");
}

// ============================================================================
// WIFI SETUP
// ============================================================================

void setupWiFi() {
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.println("✅ WiFi connected successfully!");
    Serial.println("📍 IP Address: " + WiFi.localIP().toString());
    digitalWrite(STATUS_LED_PIN, HIGH); // Turn on status LED
  } else {
    Serial.println();
    Serial.println("❌ WiFi connection failed!");
    digitalWrite(STATUS_LED_PIN, LOW);
  }
}

// ============================================================================
// TELEGRAM BOT SETUP
// ============================================================================

void setupTelegram() {
  // Set certificate for HTTPS requests
  client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
  
  // Test bot connection
  String botInfo = bot.getMe();
  if (botInfo.indexOf("true") > 0) {
    Serial.println("✅ Telegram bot connected successfully");
  } else {
    Serial.println("❌ Telegram bot connection failed");
  }
}

// ============================================================================
// DOORBELL HANDLING
// ============================================================================

void handleDoorbell() {
  // Read doorbell button state
  bool currentDoorbellState = !digitalRead(DOORBELL_PIN); // Inverted due to pull-up
  
  // Debounce the button
  if (currentDoorbellState != lastDoorbellState) {
    lastDebounceTime = millis();
  }
  
  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (currentDoorbellState != doorbellPressed) {
      doorbellPressed = currentDoorbellState;
      
      if (doorbellPressed && !captureInProgress) {
        Serial.println("🔔 Doorbell pressed! Capturing image...");
        captureAndSendImage();
      }
    }
  }
  
  lastDoorbellState = currentDoorbellState;
}

// ============================================================================
// IMAGE CAPTURE AND SENDING
// ============================================================================

void captureAndSendImage() {
  if (captureInProgress) {
    Serial.println("⚠️ Capture already in progress, skipping...");
    return;
  }
  
  captureInProgress = true;
  
  // Turn on flash LED for better image quality
  digitalWrite(FLASH_LED_PIN, HIGH);
  delay(100);
  
  // Capture image
  Serial.println("📸 Capturing image...");
  fb = esp_camera_fb_get();
  
  if (!fb) {
    Serial.println("❌ Camera capture failed");
    digitalWrite(FLASH_LED_PIN, LOW);
    captureInProgress = false;
    return;
  }
  
  Serial.printf("📸 Image captured: %dx%d %db\n", fb->width, fb->height, fb->len);
  
  // Turn off flash LED
  digitalWrite(FLASH_LED_PIN, LOW);
  
  // Send to Telegram
  bool sent = sendTelegramPhoto();
  
  if (sent) {
    Serial.println("✅ Image sent to Telegram successfully");
  } else {
    Serial.println("❌ Failed to send image to Telegram");
  }
  
  // Return the frame buffer back to the driver for reuse
  esp_camera_fb_return(fb);
  fb = NULL;
  
  captureInProgress = false;
}

// ============================================================================
// TELEGRAM FUNCTIONS
// ============================================================================

bool sendTelegramPhoto() {
  if (!fb) {
    Serial.println("❌ No image buffer available");
    return false;
  }
  
  // Prepare message with timestamp and IP
  String message = "🚨 Doorbell Alert: Someone is at your door!\n";
  message += "📸 Image captured at: " + getCurrentTime();
  message += "\n📍 IP: " + WiFi.localIP().toString();
  
  // Send photo with caption
  bool sent = bot.sendPhotoByBinary(CHAT_ID, "image/jpeg", fb->len,
                                   [](uint8_t* ptr, size_t size, size_t index) -> size_t {
                                     memcpy(ptr, fb->buf + index, size);
                                     return size;
                                   },
                                   message);
  
  return sent;
}

void sendTelegramMessage(String message) {
  bool sent = bot.sendMessage(CHAT_ID, message, "");
  if (sent) {
    Serial.println("✅ Telegram message sent: " + message);
  } else {
    Serial.println("❌ Failed to send Telegram message");
  }
}

String getCurrentTime() {
  // Simple time string (you can add RTC module for accurate time)
  unsigned long currentTime = millis();
  unsigned long seconds = currentTime / 1000;
  unsigned long minutes = seconds / 60;
  unsigned long hours = minutes / 60;
  
  return String(hours) + ":" + 
         String(minutes % 60) + ":" + 
         String(seconds % 60);
}

// ============================================================================
// WEB SERVER SETUP
// ============================================================================

void setupWebServer() {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.max_uri_handlers = 16;
  
  // Start camera HTTP server
  if (httpd_start(&camera_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(camera_httpd, &capture_uri);
    httpd_register_uri_handler(camera_httpd, &status_uri);
  }
  
  config.server_port += 1;
  config.ctrl_port += 1;
  
  // Start stream HTTP server
  if (httpd_start(&stream_httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(stream_httpd, &stream_uri);
  }
}

// ============================================================================
// WEB SERVER HANDLERS
// ============================================================================

static const char PROGMEM INDEX_HTML[] = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <title>Smart Doorbell Camera</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial, sans-serif; margin: 0; padding: 20px; background: #f0f0f0; }
        .container { max-width: 800px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }
        h1 { color: #333; text-align: center; }
        .button { background: #007bff; color: white; padding: 10px 20px; border: none; border-radius: 5px; cursor: pointer; margin: 5px; }
        .button:hover { background: #0056b3; }
        .status { padding: 10px; margin: 10px 0; border-radius: 5px; }
        .online { background: #d4edda; color: #155724; border: 1px solid #c3e6cb; }
        .offline { background: #f8d7da; color: #721c24; border: 1px solid #f5c6cb; }
        #stream { width: 100%; max-width: 640px; height: auto; margin: 20px 0; }
    </style>
</head>
<body>
    <div class="container">
        <h1>🚪 Smart Doorbell Camera</h1>
        <div id="status" class="status online">✅ System Online</div>
        <p><strong>IP Address:</strong> <span id="ip">Loading...</span></p>
        <p><strong>WiFi Status:</strong> <span id="wifi">Loading...</span></p>
        <hr>
        <h2>Live Stream</h2>
        <img id="stream" src="/stream" alt="Live Stream">
        <br>
        <button class="button" onclick="captureImage()">📸 Capture Image</button>
        <button class="button" onclick="refreshStatus()">🔄 Refresh Status</button>
        <hr>
        <h2>System Information</h2>
        <p><strong>Camera:</strong> OV2640</p>
        <p><strong>Resolution:</strong> 1600x1200</p>
        <p><strong>Telegram:</strong> Connected</p>
    </div>
    
    <script>
        function captureImage() {
            fetch('/capture')
                .then(response => response.blob())
                .then(blob => {
                    const url = window.URL.createObjectURL(blob);
                    const a = document.createElement('a');
                    a.href = url;
                    a.download = 'doorbell_capture.jpg';
                    a.click();
                });
        }
        
        function refreshStatus() {
            fetch('/status')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('ip').textContent = data.ip;
                    document.getElementById('wifi').textContent = data.wifi;
                });
        }
        
        // Auto-refresh status every 30 seconds
        setInterval(refreshStatus, 30000);
        refreshStatus();
    </script>
</body>
</html>
)rawliteral";

static esp_err_t index_handler(httpd_req_t *req) {
  httpd_resp_set_type(req, "text/html");
  return httpd_resp_send(req, (const char *)INDEX_HTML, strlen(INDEX_HTML));
}

static esp_err_t capture_handler(httpd_req_t *req) {
  camera_fb_t * fb = NULL;
  esp_err_t res = ESP_OK;
  
  fb = esp_camera_fb_get();
  if (!fb) {
    Serial.println("Camera capture failed");
    httpd_resp_send_500(req);
    return ESP_FAIL;
  }
  
  httpd_resp_set_type(req, "image/jpeg");
  httpd_resp_set_hdr(req, "Content-Disposition", "inline; filename=capture.jpg");
  
  res = httpd_resp_send(req, (const char *)fb->buf, fb->len);
  esp_camera_fb_return(fb);
  
  return res;
}

static esp_err_t stream_handler(httpd_req_t *req) {
  camera_fb_t * fb = NULL;
  esp_err_t res = ESP_OK;
  size_t _jpg_buf_len = 0;
  uint8_t * _jpg_buf = NULL;
  char * part_buf[64];
  
  res = httpd_resp_set_type(req, _STREAM_CONTENT_TYPE);
  if(res != ESP_OK){
    return res;
  }
  
  while(true){
    fb = esp_camera_fb_get();
    if (!fb) {
      Serial.println("Camera capture failed");
      res = ESP_FAIL;
    } else {
      if(fb->format != PIXFORMAT_JPEG){
        bool jpeg_converted = frame2jpg(fb, 80, &_jpg_buf, &_jpg_buf_len);
        esp_camera_fb_return(fb);
        fb = NULL;
        if(!jpeg_converted){
          Serial.println("JPEG conversion failed");
          res = ESP_FAIL;
        }
      } else {
        _jpg_buf_len = fb->len;
        _jpg_buf = fb->buf;
      }
    }
    if(res == ESP_OK){
      res = httpd_resp_send_chunk(req, (const char *)part_buf[0], _jpg_buf_len);
    }
    if(res == ESP_OK){
      res = httpd_resp_send_chunk(req, _STREAM_BOUNDARY, strlen(_STREAM_BOUNDARY));
    }
    if(fb){
      esp_camera_fb_return(fb);
      fb = NULL;
      _jpg_buf = NULL;
    } else if(_jpg_buf){
      free(_jpg_buf);
      _jpg_buf = NULL;
    }
    if(res != ESP_OK){
      break;
    }
  }
  return res;
}

static esp_err_t status_handler(httpd_req_t *req) {
  static char json_response[1024];
  
  snprintf(json_response, sizeof(json_response),
           "{\"ip\":\"%s\",\"wifi\":\"%s\",\"uptime\":%lu}",
           WiFi.localIP().toString().c_str(),
           WiFi.status() == WL_CONNECTED ? "Connected" : "Disconnected",
           millis() / 1000);
  
  httpd_resp_set_type(req, "application/json");
  httpd_resp_send(req, json_response, strlen(json_response));
  
  return ESP_OK;
}

// URI handlers
static const httpd_uri_t index_uri = {
  .uri       = "/",
  .method    = HTTP_GET,
  .handler   = index_handler,
  .user_ctx  = NULL
};

static const httpd_uri_t capture_uri = {
  .uri       = "/capture",
  .method    = HTTP_GET,
  .handler   = capture_handler,
  .user_ctx  = NULL
};

static const httpd_uri_t stream_uri = {
  .uri       = "/stream",
  .method    = HTTP_GET,
  .handler   = stream_handler,
  .user_ctx  = NULL
};

static const httpd_uri_t status_uri = {
  .uri       = "/status",
  .method    = HTTP_GET,
  .handler   = status_handler,
  .user_ctx  = NULL
};

// Stream content type
static const char* _STREAM_CONTENT_TYPE = "multipart/x-mixed-replace;boundary=" PART_BOUNDARY;
static const char* _STREAM_BOUNDARY = "\r\n--" PART_BOUNDARY "\r\n";
static const char* _STREAM_PART = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

#define PART_BOUNDARY "123456789000000000000987654321"
