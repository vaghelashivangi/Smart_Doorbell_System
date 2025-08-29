# Smart Doorbell Setup Checklist

Use this checklist to ensure you complete all necessary steps for setting up your Smart Doorbell Security System.

## 📋 Pre-Setup Requirements

### Hardware Components
- [ ] ESP32-CAM module (with OV2640 camera)
- [ ] Push button (doorbell switch)
- [ ] Breadboard and jumper wires
- [ ] USB cable for programming
- [ ] 5V/2A power supply
- [ ] 220Ω resistor (for status LED, optional)
- [ ] LED (for status indicator, optional)

### Software Requirements
- [ ] Arduino IDE installed
- [ ] ESP32 board package installed
- [ ] Required libraries installed:
  - [ ] UniversalTelegramBot
  - [ ] ArduinoJson
  - [ ] WiFi (built-in)
  - [ ] HTTPClient (built-in)

## 🔧 Hardware Setup

### Wiring Connections
- [ ] Connect 5V power supply to ESP32-CAM Pin 1
- [ ] Connect GND to ESP32-CAM Pin 15 or 16
- [ ] Connect push button to ESP32-CAM Pin 6 (GPIO2)
- [ ] Connect other button terminal to GND
- [ ] Connect status LED to ESP32-CAM Pin 8 (GPIO12) via 220Ω resistor (optional)
- [ ] Connect LED cathode to GND (optional)

### Power Supply
- [ ] Verify 5V/2A power supply is working
- [ ] Check all connections for proper polarity
- [ ] Ensure no short circuits
- [ ] Test power supply with multimeter

##  Telegram Bot Setup

### Create Bot
- [ ] Open Telegram and search for @BotFather
- [ ] Send `/start` to BotFather
- [ ] Send `/newbot` to create new bot
- [ ] Enter bot name (e.g., "Smart Doorbell")
- [ ] Enter bot username (must end with 'bot')
- [ ] Copy and save the bot token

### Get Chat ID
- [ ] Send `/start` to your new bot
- [ ] Open browser and go to: `https://api.telegram.org/bot<YOUR_TOKEN>/getUpdates`
- [ ] Find your Chat ID in the JSON response
- [ ] Save the Chat ID number

### Test Bot
- [ ] Send a test message to your bot
- [ ] Verify bot responds or receives messages
- [ ] Check bot permissions (should allow sending photos)

## 💻 Software Configuration

### Arduino IDE Setup
- [ ] Open Arduino IDE
- [ ] Install ESP32 board package if not already installed
- [ ] Install required libraries:
  - [ ] UniversalTelegramBot by Brian Lough
  - [ ] ArduinoJson by Benoit Blanchon

### Code Configuration
- [ ] Open `firmware/smart_doorbell.ino`
- [ ] Update WiFi credentials:
  - [ ] Replace `YOUR_WIFI_SSID` with your WiFi name
  - [ ] Replace `YOUR_WIFI_PASSWORD` with your WiFi password
- [ ] Update Telegram credentials:
  - [ ] Replace `YOUR_BOT_TOKEN_HERE` with your bot token
  - [ ] Replace `YOUR_CHAT_ID_HERE` with your chat ID

### Board Configuration
- [ ] Select board: **Tools → Board → ESP32 Arduino → AI Thinker ESP32-CAM**
- [ ] Select port (usually COM3, COM4, etc.)
- [ ] Set upload speed to 115200

##  Upload and Testing

### Programming Mode
- [ ] Connect GPIO0 to GND (puts ESP32-CAM in programming mode)
- [ ] Connect USB cable to computer
- [ ] Press and hold reset button, then release
- [ ] Verify ESP32-CAM is detected by Arduino IDE

### Upload Code
- [ ] Click Upload button in Arduino IDE
- [ ] Wait for upload to complete successfully
- [ ] Check for any compilation errors
- [ ] Verify upload success message

### Normal Operation
- [ ] Disconnect GPIO0 from GND
- [ ] Press reset button to start normal operation
- [ ] Open Serial Monitor (115200 baud)
- [ ] Check for startup messages

##  System Testing

### Initial Startup Test
- [ ] Verify Serial Monitor shows startup sequence
- [ ] Check WiFi connection success
- [ ] Verify Telegram bot connection
- [ ] Note the IP address displayed

### Telegram Notification Test
- [ ] Press the doorbell button
- [ ] Check Telegram for notification
- [ ] Verify image is attached to message
- [ ] Check message format and content

### Web Interface Test
- [ ] Open browser and go to ESP32-CAM IP address
- [ ] Verify web dashboard loads
- [ ] Check live stream functionality
- [ ] Test manual image capture button
- [ ] Verify status information displays correctly

### Live Stream Test
- [ ] Navigate to `/stream` endpoint
- [ ] Verify live video feed works
- [ ] Check video quality and frame rate
- [ ] Test on different browsers/devices

##  Troubleshooting Checklist

### If WiFi Won't Connect
- [ ] Check WiFi credentials are correct
- [ ] Verify WiFi signal strength
- [ ] Check WiFi password format
- [ ] Try restarting ESP32-CAM

### If Telegram Notifications Don't Work
- [ ] Verify bot token is correct
- [ ] Check chat ID format
- [ ] Ensure bot has permission to send messages
- [ ] Test bot with manual message

### If Camera Doesn't Work
- [ ] Check camera connections
- [ ] Verify sufficient lighting
- [ ] Check power supply stability
- [ ] Restart ESP32-CAM

### If Web Interface Doesn't Load
- [ ] Check IP address in Serial Monitor
- [ ] Verify network connectivity
- [ ] Try different browser
- [ ] Check firewall settings

##  Performance Verification

### Response Time Test
- [ ] Measure time from button press to Telegram notification
- [ ] Should be 2-4 seconds total
- [ ] Note any delays or issues

### Image Quality Test
- [ ] Check image resolution and clarity
- [ ] Verify proper lighting with flash LED
- [ ] Test in different lighting conditions
- [ ] Check file size (should be 100-300KB)

### Reliability Test
- [ ] Test multiple button presses
- [ ] Verify no false triggers
- [ ] Check system stability over time
- [ ] Monitor memory usage

##  Security Verification

### Network Security
- [ ] Change default WiFi credentials
- [ ] Use strong passwords
- [ ] Keep bot token private
- [ ] Consider network isolation

### Physical Security
- [ ] Secure ESP32-CAM mounting
- [ ] Protect from weather/moisture
- [ ] Ensure stable power supply
- [ ] Check for tampering resistance

##  Documentation

### Final Setup
- [ ] Document IP address for future reference
- [ ] Save bot token and chat ID securely
- [ ] Note any custom configurations
- [ ] Create backup of working code

### Maintenance Schedule
- [ ] Plan regular firmware updates
- [ ] Schedule periodic testing
- [ ] Monitor system logs
- [ ] Check for new features/improvements

##  Final Verification

### Complete System Test
- [ ] **Hardware**: All components working correctly
- [ ] **Software**: Code uploaded and running
- [ ] **WiFi**: Stable connection established
- [ ] **Telegram**: Notifications working properly
- [ ] **Camera**: Image capture and quality good
- [ ] **Web Interface**: All features functional
- [ ] **Security**: System properly secured

### User Training
- [ ] Understand how to check notifications
- [ ] Know how to access web interface
- [ ] Understand system status indicators
- [ ] Know how to troubleshoot common issues

---

##  Congratulations!

If you've completed all items on this checklist,  Smart Doorbell Security System is ready for use!

### Next Steps
- [ ] Mount ESP32-CAM in desired location
- [ ] Install doorbell button at entrance
- [ ] Test system in real-world conditions
- [ ] Share with family members
- [ ] Consider additional features (motion detection, multiple cameras, etc.)


