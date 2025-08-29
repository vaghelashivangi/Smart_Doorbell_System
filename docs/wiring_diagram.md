# Hardware Wiring Diagram

This document provides detailed wiring instructions for the Smart Doorbell Security System.

## Components Required

- **ESP32-CAM Module** (with OV2640 camera)
- **Push Button** (doorbell switch)
- **Breadboard** (optional, for prototyping)
- **Jumper Wires**
- **USB Cable** (for programming)
- **5V Power Supply** (2A recommended)

## ESP32-CAM Pin Layout

```
ESP32-CAM (AI Thinker) Pin Layout:
┌─────────────────────────────────────────┐
│                                         │
│  ┌─────────────────────────────────────┐ │
│  │            OV2640 Camera            │ │
│  └─────────────────────────────────────┘ │
│                                         │
│  ┌─────────────────────────────────────┐ │
│  │            ESP32-CAM                │ │
│  │                                     │ │
│  │  ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ │ │
│  │  │1│ │2│ │3│ │4│ │5│ │6│ │7│ │8│ │ │ │
│  │  └─┘ └─┘ └─┘ └─┘ └─┘ └─┘ └─┘ └─┘ │ │
│  │                                     │ │
│  │  ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ ┌─┐ │ │
│  │  │9│ │10│ │11│ │12│ │13│ │14│ │15│ │16│ │ │
│  │  └─┘ └─┘ └─┘ └─┘ └─┘ └─┘ └─┘ └─┘ │ │
│  └─────────────────────────────────────┘ │
│                                         │
│  ┌─────────────────────────────────────┐ │
│  │            Programming              │ │
│  │            Interface                │ │
│  └─────────────────────────────────────┘ │
└─────────────────────────────────────────┘
```

## Pin Definitions

| Pin | GPIO | Function | Description |
|-----|------|----------|-------------|
| 1   | 5V   | Power    | 5V Power Supply |
| 2   | 3.3V | Power    | 3.3V Power Supply |
| 3   | U0R  | UART     | UART RX (Programming) |
| 4   | U0T  | UART     | UART TX (Programming) |
| 5   | GPIO0| Boot     | Boot Mode (Connect to GND for programming) |
| 6   | GPIO2| Input    | **Doorbell Button** |
| 7   | GPIO4| Output   | **Flash LED** |
| 8   | GPIO12| Output  | **Status LED** (Optional) |
| 9   | GPIO13| Input   | Not used |
| 10  | GPIO14| Input   | Not used |
| 11  | GPIO15| Input   | Not used |
| 12  | GPIO16| Input   | Not used |
| 13  | GPIO1 | UART    | UART TX (Alternative) |
| 14  | GPIO3 | UART    | UART RX (Alternative) |
| 15  | GND   | Ground   | Ground |
| 16  | GND   | Ground   | Ground |

## Detailed Wiring Diagram

```
Power Supply (5V/2A)
    │
    ├─── 5V ──────────────────┐
    │                         │
    └─── GND ─────────────────┼─── ESP32-CAM Pin 15/16
                              │
                              │
Push Button (Doorbell)        │
    ┌─────────┐               │
    │ Button  │               │
    │    ┌───┼───────────────┼─── ESP32-CAM Pin 6 (GPIO2)
    │    │   │               │
    │    └───┼───────────────┼─── GND
    └─────────┘               │
                              │
Status LED (Optional)         │
    ┌─────────┐               │
    │  LED    │               │
    │  ┌───┼──┼───────────────┼─── ESP32-CAM Pin 8 (GPIO12)
    │  │   │  │               │
    │  └───┼──┼───────────────┼─── GND (via 220Ω resistor)
    └──────┘  │               │
              │               │
Flash LED (Built-in)          │
    ┌─────────┐               │
    │  LED    │               │
    │  ┌───┼──┼───────────────┼─── ESP32-CAM Pin 7 (GPIO4)
    │  │   │  │               │
    │  └───┼──┼───────────────┼─── GND (built-in)
    └──────┘  │               │
              │               │
Programming Interface         │
    ┌─────────┐               │
    │ USB     │               │
    │ Cable   │               │
    │  ┌───┼──┼───────────────┼─── ESP32-CAM Pin 3 (U0R)
    │  │   │  │               │
    │  └───┼──┼───────────────┼─── ESP32-CAM Pin 4 (U0T)
    └──────┘  │               │
              │               │
Boot Mode (Programming)       │
    ┌─────────┐               │
    │ GPIO0   │               │
    │  ┌───┼──┼───────────────┼─── ESP32-CAM Pin 5 (GPIO0)
    │  │   │  │               │
    │  └───┼──┼───────────────┼─── GND (for programming)
    └──────┘  │               │
              │               │
              └───────────────┴─── ESP32-CAM
```

## Breadboard Layout

```
Breadboard Layout:
┌─────────────────────────────────────────────────────────┐
│                                                         │
│  Power Rail (+)                                         │
│  ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ │
│  │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │
│  └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ │
│                                                         │
│  ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ │
│  │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │
│  └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ │
│                                                         │
│  ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ │
│  │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │
│  └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ │
│                                                         │
│  ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ │
│  │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │
│  └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ │
│                                                         │
│  Power Rail (-)                                         │
│  ┌─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┐ │
│  │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │ │
│  └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘ │
└─────────────────────────────────────────────────────────┘

Connections:
- 5V Power → Power Rail (+)
- GND → Power Rail (-)
- ESP32-CAM Pin 1 (5V) → Power Rail (+)
- ESP32-CAM Pin 15/16 (GND) → Power Rail (-)
- ESP32-CAM Pin 6 (GPIO2) → Push Button → Power Rail (-)
- ESP32-CAM Pin 8 (GPIO12) → 220Ω Resistor → LED → Power Rail (-)
```

## Step-by-Step Wiring Instructions

### Step 1: Power Connections
1. Connect 5V power supply to ESP32-CAM Pin 1
2. Connect GND to ESP32-CAM Pin 15 or 16
3. Ensure stable 5V/2A power supply

### Step 2: Doorbell Button
1. Connect one terminal of push button to ESP32-CAM Pin 6 (GPIO2)
2. Connect other terminal to GND
3. Button should be normally open (NO)

### Step 3: Status LED (Optional)
1. Connect ESP32-CAM Pin 8 (GPIO12) to 220Ω resistor
2. Connect resistor to LED anode (+)
3. Connect LED cathode (-) to GND

### Step 4: Programming Setup
1. Connect USB cable to computer
2. Connect GPIO0 to GND for programming mode
3. Press reset button to enter programming mode

## Component Specifications

### ESP32-CAM Module
- **Model**: AI Thinker ESP32-CAM
- **Camera**: OV2640 (2MP)
- **Operating Voltage**: 5V
- **Current Draw**: 200-500mA
- **WiFi**: 802.11 b/g/n
- **Bluetooth**: 4.2 BR/EDR and BLE

### Push Button
- **Type**: Momentary push button
- **Rating**: 12V/50mA minimum
- **Contact**: Normally Open (NO)
- **Mounting**: Through-hole or panel mount

### Status LED
- **Type**: Standard 5mm LED
- **Color**: Any color (red, green, blue, etc.)
- **Forward Voltage**: 2-3.3V
- **Current**: 20mA (with 220Ω resistor)

### Power Supply
- **Voltage**: 5V DC
- **Current**: 2A minimum
- **Type**: Switching power supply recommended
- **Connector**: 2.1mm barrel jack or USB

## Safety Considerations

1. **Power Supply**: Use a regulated 5V power supply
2. **Current Rating**: Ensure power supply can handle 2A
3. **Polarity**: Double-check all connections before powering on
4. **Heat**: ESP32-CAM can get warm during operation
5. **Moisture**: Keep electronics away from moisture

## Testing Connections

### Before Powering On
1. Check all connections with multimeter
2. Verify no short circuits
3. Ensure proper polarity
4. Check button continuity

### After Powering On
1. Check Serial Monitor for startup messages
2. Verify WiFi connection
3. Test doorbell button functionality
4. Check LED indicators

## Troubleshooting

### Common Issues
1. **No power**: Check 5V and GND connections
2. **Button not working**: Check GPIO2 connection and pull-up resistor
3. **LED not working**: Check GPIO12 connection and resistor
4. **Programming issues**: Ensure GPIO0 is connected to GND

### Debug Steps
1. Use multimeter to check voltages
2. Verify connections with continuity test
3. Check Serial Monitor for error messages
4. Test components individually

---

**Follow this wiring diagram carefully to ensure proper operation of your Smart Doorbell Security System! 🔧**
