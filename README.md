# GPS-Test-Utility
A simple Arduino utility to test a NEO-6M GPS module and read raw NMEA sentences.

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Platform](https://img.shields.io/badge/platform-Arduino-green.svg)

## 📋 Overview
This project provides a minimal script to verify that your GPS module is functioning correctly before integrating it into larger projects (such as Res'Q-Wave). It reads raw NMEA sentences from a NEO-6M GPS module via `SoftwareSerial` and prints them directly to the Arduino IDE Serial Monitor.

## ✨ Features
- Minimal code for quick testing
- Direct reading of raw NMEA sentences
- Easy verification of GPS fixes
- Excellent for troubleshooting GPS module issues

## 🛠️ Hardware Requirements
| Component | Specification | Quantity |
|:----------|:-------------|:---------|
| Arduino Board | Uno or Nano | 1 |
| GPS Module | u-blox NEO-6M with ceramic antenna | 1 |
| Jumper Wires | M-M or M-F (depending on setup) | 4 |

## 📦 Software Requirements
- Arduino IDE (v1.8.x or v2.x)
- Arduino AVR Boards package
- Built-in `SoftwareSerial` library (no installation required)

## 🔌 Wiring Diagram
```
  Arduino          NEO-6M GPS
  -------          ----------
    5V      ----->   VCC
    GND     ----->   GND
    Pin 4   ----->   TX
    Pin 3   ----->   RX
```

| Arduino Pin | GPS Pin | Description |
|:---|:---|:---|
| 5V | VCC | Power supply |
| GND | GND | Ground connection |
| D4 | TX | Software RX: Receives data from GPS |
| D3 | RX | Software TX: Sends data to GPS |

## 🚀 Getting Started

### Step 1: Hardware Setup
1. Connect the GPS module to your Arduino following the wiring diagram above.
2. Ensure the GPS antenna is attached securely to the NEO-6M module.

### Step 2: Software Setup
1. Open `gps_test/gps_test.ino` in the Arduino IDE.
2. Select your Arduino board (e.g., Arduino Uno) and the correct COM port from the Tools menu.

### Step 3: Upload & Run
1. Click **Upload**.
2. Open the **Serial Monitor** in the Arduino IDE.
3. Set the baud rate to **9600** in the Serial Monitor.
4. You should see `Reading GPS NMEA sentences...` followed by raw data blocks.

## 📖 How It Works
The Arduino uses the `SoftwareSerial` library to create a secondary serial port on pins 3 and 4, allowing it to communicate with the GPS module while keeping the main hardware Serial (pins 0 and 1) available for sending data to your computer.

The main loop continuously checks if data is available from the GPS module. If it is, the code reads it character-by-character and prints it out to the Serial Monitor.

### Reading NMEA Sentences
The raw data you see are NMEA 0183 sentences. They start with a `$` and end with a checksum.
- **$GPGGA**: Global Positioning System Fix Data. Contains time, latitude, longitude, and fix quality.
- **$GPRMC**: Recommended Minimum Specific GPS/TRANSIT Data. Contains time, date, position, course, and speed.
- **$GPGSV**: GPS Satellites in View.

### How to Know You Have a Fix
If the GPS doesn't have a fix yet, the location fields in the sentences will be empty. For example, a `$GPGGA` sentence without a fix looks like:
`$GPGGA,123519,,,,,0,00,,,M,,M,,*47`

When a fix is acquired, it will populate the latitude and longitude:
`$GPGGA,123519,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47`

*Note the `1` after the E, indicating a valid GPS fix.*

### Tips for Getting a GPS Fix
- **Go Outdoors:** GPS signals are weak and struggle to penetrate buildings.
- **Clear Sky View:** Ensure the ceramic antenna is pointing upwards with a direct, unobstructed view of the sky.
- **Patience:** A "Cold Start" (first time powering on or after moving a long distance) can take 1-5 minutes to get a fix. Subsequent "Hot Starts" will be much faster.

## ⚙️ Configuration
- **Baud Rate:** Most NEO-6M modules operate at 9600 baud by default. If your module uses a different baud rate (e.g., 4800 or 115200), update `gpsSerial.begin(9600);` to match.
- **Pins:** You can change the SoftwareSerial pins by modifying `SoftwareSerial gpsSerial(4, 3);`.

## 🔧 Troubleshooting
- **No data in Serial Monitor?** 
  - Check that the Serial Monitor is set to 9600 baud.
  - Verify your TX/RX connections (GPS TX connects to Arduino RX Pin 4).
  - Ensure the GPS module has power (is a light on?).
- **Garbage characters in Serial Monitor?**
  - Check if the GPS module uses a different baud rate. Try changing `gpsSerial.begin(9600);` to 4800 or 115200.

## 📄 License
MIT License — see [LICENSE](LICENSE)

## 👤 Author
**Abdur Raheem N** — [@abdur-18](https://github.com/abdur-18)
