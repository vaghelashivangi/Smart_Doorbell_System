# Smart Doorbell Security System

Smart doorbell system using ESP32-CAM that captures images when the doorbell is pressed and sends notifications via Telegram, plus provides live video streaming.

##  Project Overview

This smart doorbell system combines security monitoring with modern IoT capabilities:

- **Image Capture**: ESP32-CAM captures high-quality images when doorbell is pressed
- **Telegram Notifications**: Instant alerts with captured images sent to your Telegram account
- **Live Streaming**: Real-time video feed accessible via web browser
- **Wi-Fi Connectivity**: Seamless integration with your home network

## Hardware Requirements

### Components List
- **ESP32-CAM Module** (with OV2640 camera)
- **Arduino Uno** (optional, for additional sensor control)
- **Push Button** (doorbell switch)
- **Breadboard** and jumper wires
- **USB Cable** (for programming ESP32-CAM)
- **Power Supply** (5V/2A recommended for stable operation)

### Wiring Diagram

```
ESP32-CAM Pin Connections:
┌─────────────────┐
│   ESP32-CAM     │
│                 │
│ 5V/VCC ────────┼─── 5V Power Supply
│ GND ───────────┼─── GND
│ GPIO 2 ────────┼─── Push Button (one terminal)
│                 │   (other terminal to GND)
│ GPIO 0 ────────┼─── Flash Button (for programming)
│ GPIO 12 ───────┼─── LED Indicator (optional)
└─────────────────┘

Push Button Connection:
┌─────────┐
│ Button  │
│    ┌───┼─── GPIO 2 (ESP32-CAM)
│    │   │
│    └───┼─── GND
└─────────┘
```

**Note**: GPIO 0 must be connected to GND during programming/flashing.

##  Telegram Bot Setup

### Step 1: Create a Telegram Bot

1. Open Telegram and search for **@BotFather**
2. Send `/start` to begin
3. Send `/newbot` to create a new bot
4. Follow the prompts:
   - Enter a name for your bot (e.g., "Smart Doorbell")
   - Enter a username ending with 'bot' (e.g., "my_smart_doorbell_bot")
5. BotFather will provide you with a **Bot Token** (save this!)

### Step 2: Get Your Chat ID

1. Send a message to your bot
2. Open this URL in your browser (replace with your bot token):
   ```
   https://api.telegram.org/bot<YOUR_BOT_TOKEN>/getUpdates
   ```
3. Look for the "chat" object and note your "id" number
4. This is your **Chat ID**

### Step 3: Test Your Bot

Send a test message to your bot to ensure it's working properly.

##  Software Setup

### Required Libraries

Install these libraries in Arduino IDE:
1. **UniversalTelegramBot** by Brian Lough
2. **WiFi** (built-in with ESP32)
3. **HTTPClient** (built-in with ESP32)
4. **ArduinoJson** by Benoit Blanchon

### Installation Steps

1. Open Arduino IDE
2. Go to **Tools → Manage Libraries**
3. Search and install each library listed above
4. Ensure ESP32 board package is installed

## 🔧 Configuration

### WiFi and Telegram Settings

Edit the following variables in `firmware/smart_doorbell.ino`:

```cpp
// WiFi Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// Telegram Bot Configuration
#define BOT_TOKEN "YOUR_BOT_TOKEN_HERE"
#define CHAT_ID "YOUR_CHAT_ID_HERE"
```

## 📱 Flashing Instructions

### Step 1: Prepare ESP32-CAM

1. Connect GPIO 0 to GND (puts ESP32-CAM in programming mode)
2. Connect USB cable to your computer
3. Press and hold the reset button, then release it

### Step 2: Arduino IDE Setup

1. Open `firmware/smart_doorbell.ino` in Arduino IDE
2. Select board: **Tools → Board → ESP32 Arduino → AI Thinker ESP32-CAM**
3. Select port (usually COM3, COM4, etc.)
4. Update WiFi and Telegram credentials in the code

### Step 3: Upload Code

1. Click **Upload** button
2. Wait for upload to complete
3. Disconnect GPIO 0 from GND
4. Press reset button to start normal operation

##  Testing the Project

### Initial Setup Test

1. Power on the ESP32-CAM
2. Open Serial Monitor (115200 baud)
3. Check for successful WiFi connection
4. Verify Telegram bot connection

### Doorbell Test

1. Press the doorbell button
2. Check your Telegram for notification
3. Verify image is attached to the message

### Live Streaming Test

1. Find your ESP32-CAM's IP address in Serial Monitor
2. Open browser and go to: `http://[ESP32_IP_ADDRESS]/stream`
3. You should see live video feed

## Visual Examples and Output

### Hardware Setup Example
![Arduino Uno with Sensor Module]
![alt text](image.png)

 Arduino Uno connected to a sensor module with jumper wires - this shows how additional sensors can be integrated for enhanced functionality.*

### Telegram Bot Interaction (Implementation Details(Flowchart))
![Telegram Bot with ESP32-CAM]![alt text](image-1.png)

* Real Telegram chat showing ESP32-CAM bot interaction with commands like `/photo` and `/flash`, plus received image from the camera.*

### Telegram Notification Format

```
🚨 Doorbell Alert: Someone is at your door!
📸 Image captured at: 2024-01-15 14:30:25
📍 IP: 192.168.1.100
```



### Live Stream Access

- **Stream URL**: `http://192.168.1.100/stream`
- **Still Image**: `http://192.168.1.100/capture`
- **Control Panel**: `http://192.168.1.100/`

### Hardware Integration Examples

The Arduino Uno can be used for additional sensor control as shown in the hardware example above. This allows for:

- **Motion Sensors**: PIR sensors for movement detection
- **Light Sensors**: LDR for ambient light monitoring  
- **Temperature Sensors**: DHT22 for environmental monitoring
- **Sound Sensors**: Microphone modules for audio detection

### Telegram Bot Commands

The system supports these commands:
- `/start` - Initialize the bot
- `/flash` - Toggle the flash LED
- `/photo` -  capture and send an image
- Automatic doorbell alerts with images

##  Troubleshooting

### Common Issues

1. **ESP32-CAM not connecting to WiFi**
   - Check SSID and password
   - Ensure WiFi signal is strong enough
   - Try restarting the device

2. **Telegram notifications not working**
   - Verify bot token is correct
   - Check chat ID format
   - Ensure bot has permission to send messages

3. **Image capture issues**
   - Check camera connections
   - Verify sufficient lighting
   - Restart ESP32-CAM

4. **Live stream not working**
   - Check IP address in Serial Monitor
   - Ensure browser supports MJPEG
   - Try different browser

### Debug Information

Enable debug mode by uncommenting:
```cpp
#define DEBUG_MODE
```

##  Technical Specifications

- **Camera**: OV2640 (2MP)
- **Image Format**: JPEG
- **Resolution**: 1600x1200 (configurable)
- **WiFi**: 802.11 b/g/n
- **Operating Voltage**: 5V
- **Current Draw**: ~200mA (normal), ~500mA (capturing)

##  Security Considerations

- Change default WiFi credentials
- Use strong passwords
- Keep bot token private
- Consider adding authentication for web interface
- Regularly update firmware

##  License

This project is open source and available under the MIT License.

##  Contributing

Feel free to submit issues, feature requests, or pull requests to improve this project.

---


