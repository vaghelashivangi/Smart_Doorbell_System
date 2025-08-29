# Telegram Bot Setup Guide

This guide will walk you through creating a Telegram bot and obtaining the necessary credentials for the Smart Doorbell system.

## Prerequisites

- A Telegram account
- Access to Telegram (web or mobile app)

## Step 1: Create a Telegram Bot

### 1.1 Find BotFather
1. Open Telegram (web or mobile app)
2. Search for **@BotFather** in the search bar
3. Click on the official BotFather account (verified with blue checkmark)

### 1.2 Start BotFather
1. Click **Start** or send `/start` to BotFather
2. You'll receive a welcome message with available commands

### 1.3 Create New Bot
1. Send `/newbot` to BotFather
2. BotFather will ask for a display name for your bot
   - Enter: `Smart Doorbell` (or any name you prefer)
3. BotFather will ask for a username
   - Enter: `my_smart_doorbell_bot` (must end with 'bot' and be unique)
   - If username is taken, try variations like `my_doorbell_2024_bot`

### 1.4 Get Bot Token
1. If successful, BotFather will send you a message with your bot's details
2. **IMPORTANT**: Copy the bot token (looks like: `123456789:ABCdefGHIjklMNOpqrsTUVwxyz`)
3. Save this token securely - you'll need it for the ESP32-CAM code

**Example BotFather Response:**
```
Use this token to access the HTTP API:
123456789:ABCdefGHIjklMNOpqrsTUVwxyz

Keep your token secure and store it safely, it can be used by anyone to control your bot.
```

## Step 2: Get Your Chat ID

### 2.1 Send Message to Your Bot
1. Search for your bot using the username you created
2. Click **Start** or send `/start` to your bot
3. Your bot will respond (even if it's just a default message)

### 2.2 Get Chat ID via API
1. Open your web browser
2. Go to this URL (replace `YOUR_BOT_TOKEN` with your actual token):
   ```
   https://api.telegram.org/botYOUR_BOT_TOKEN/getUpdates
   ```

3. You should see a JSON response like this:
   ```json
   {
     "ok": true,
     "result": [
       {
         "update_id": 123456789,
         "message": {
           "message_id": 1,
           "from": {
             "id": 987654321,
             "is_bot": false,
             "first_name": "Your Name",
             "username": "your_username"
           },
           "chat": {
             "id": 987654321,
             "first_name": "Your Name",
             "username": "your_username",
             "type": "private"
           },
           "date": 1640995200,
           "text": "/start"
         }
       }
     ]
   }
   ```

4. **IMPORTANT**: Note the `"id"` number in the `"from"` section (e.g., `987654321`)
   - This is your Chat ID
   - Save this number - you'll need it for the ESP32-CAM code

### 2.3 Alternative Method: Use @userinfobot
If the API method doesn't work:
1. Search for **@userinfobot** in Telegram
2. Send `/start` to @userinfobot
3. It will reply with your user information including your Chat ID

## Step 3: Test Your Bot

### 3.1 Send Test Message
1. Go back to your bot
2. Send any message (e.g., "Hello bot!")
3. Check the API response again to confirm it's working

### 3.2 Verify Bot Permissions
Your bot should have these permissions by default:
- ✅ Send messages
- ✅ Send photos
- ✅ Send files

## Step 4: Update ESP32-CAM Code

### 4.1 Update Configuration
In your `firmware/smart_doorbell.ino` file, update these lines:

```cpp
// Replace with your actual values
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
#define BOT_TOKEN "123456789:ABCdefGHIjklMNOpqrsTUVwxyz"
#define CHAT_ID "987654321"
```

### 4.2 Or Update config.h (if using separate config file)
In `firmware/config.h`:

```cpp
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
#define TELEGRAM_BOT_TOKEN "123456789:ABCdefGHIjklMNOpqrsTUVwxyz"
#define TELEGRAM_CHAT_ID "987654321"
```

## Step 5: Test the Complete System

### 5.1 Upload Code to ESP32-CAM
1. Upload the updated code to your ESP32-CAM
2. Open Serial Monitor (115200 baud)
3. Check for successful startup messages

### 5.2 Verify Telegram Connection
You should receive a startup message like:
```
🚪 Smart Doorbell System is now ONLINE!
📍 IP: 192.168.1.100
```

### 5.3 Test Doorbell Function
1. Press the doorbell button
2. Check your Telegram for a notification with an image
3. The message should look like:
   ```
   🚨 Doorbell Alert: Someone is at your door!
   📸 Image captured at: 1:30:25
   📍 IP: 192.168.1.100
   ```

## Troubleshooting

### Bot Token Issues
- **Invalid token**: Double-check the token from BotFather
- **Token format**: Should be numbers:letters format
- **Token security**: Never share your token publicly

### Chat ID Issues
- **Wrong Chat ID**: Make sure you're using the "from.id" not "chat.id"
- **No updates**: Send a message to your bot first, then check API
- **Multiple users**: If multiple people use the bot, you'll see multiple entries

### Bot Not Responding
- **Bot not started**: Send `/start` to your bot first
- **Bot blocked**: Unblock the bot if you accidentally blocked it
- **Bot deleted**: Create a new bot if the old one was deleted

### ESP32-CAM Issues
- **WiFi connection**: Check your WiFi credentials
- **SSL certificate**: The code includes the necessary SSL certificate
- **Memory issues**: Ensure you have enough memory for image capture

## Security Notes

1. **Keep your bot token private** - anyone with this token can control your bot
2. **Don't share your Chat ID** - this is your personal identifier
3. **Consider bot privacy** - your bot can only send messages to users who have started it
4. **Regular updates** - keep your ESP32-CAM firmware updated

## Additional Bot Features (Optional)

You can enhance your bot with additional commands:

### Add Custom Commands
Send `/setcommands` to BotFather with:
```
start - Start the bot
status - Check system status
capture - Manually capture image
stream - Get stream URL
help - Show this help message
```

### Add Bot Description
Send `/setdescription` to BotFather with:
```
Smart Doorbell Security System
Receives doorbell alerts and captures images
```

### Add Bot About
Send `/setabouttext` to BotFather with:
```
Smart Doorbell Security System
Monitors your door and sends alerts via Telegram
```

---

**Your Telegram bot is now ready to receive doorbell alerts! 🎉**
