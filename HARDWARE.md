# Hardware Guide — GPS-Test-Utility

## Components List
| Component | Specification | Quantity | Estimated Cost |
|:---|:---|:---:|:---|
| Arduino Board | Uno Rev3 or Nano V3.0 | 1 | $10 - $25 |
| GPS Module | u-blox NEO-6M with ceramic patch antenna | 1 | $5 - $10 |
| Jumper Wires | Male-to-Male (for breadboard) or Male-to-Female | 4 | ~$1 |

## Circuit Connections
| Arduino Pin | NEO-6M GPS Pin | Notes |
|:---:|:---:|:---|
| 5V | VCC | Main power supply for the module. |
| GND | GND | Common ground connection. |
| Pin 4 | TX | Software RX on Arduino receives data transmitted from the GPS. |
| Pin 3 | RX | Software TX on Arduino transmits data to the GPS (optional but good practice to connect). |

## Wiring Diagram
```text
 +---------------+             +----------------+
 |               |             |                |
 |    Arduino    |             |  NEO-6M GPS    |
 |               |             |                |
 |           5V  |------------>| VCC            |
 |           GND |------------>| GND            |
 |               |             |                |
 |      (RX) D4  |<------------| TX             |
 |      (TX) D3  |------------>| RX             |
 |               |             |                |
 +---------------+             +----------------+
```

## Assembly Notes
- **Antenna Placement:** The NEO-6M usually comes with an active ceramic patch antenna. Make sure the antenna is securely connected to the U.FL connector on the module. The flat ceramic top should be pointing towards the open sky.
- **TX/RX Crossover:** Remember that Serial communication involves crossing TX and RX. The GPS module's TX (Transmit) pin must connect to the Arduino's RX (Receive) pin, which in our `SoftwareSerial` setup is Pin 4.
- **Breadboard:** If using an Arduino Nano, you can place it on a breadboard and use Male-to-Male jumpers. For an Arduino Uno, you can use Male-to-Female jumpers to connect directly from the Uno headers to the GPS module header pins.

## Power Requirements
- **Voltage:** The NEO-6M module requires a 3.3V to 5V power supply. Connecting it to the Arduino's 5V pin is standard and works well because most modules have an onboard voltage regulator.
- **Current:** The module consumes around 50mA to 70mA during active satellite tracking. The Arduino's 5V pin can safely provide this current (up to ~500mA when powered via USB).

## Safety Warnings
- **Static Electricity:** The GPS module, especially the U.FL connector and antenna, can be sensitive to static. Ground yourself before handling it.
- **Voltage Levels:** While the VCC can take 5V, the logic levels on the TX/RX pins are often 3.3V on these modules. The Arduino (which is 5V logic) can generally read the 3.3V TX signal from the GPS without issues. However, sending a 5V signal from the Arduino to the 3.3V GPS RX pin could potentially shorten its lifespan over a long time. For simple reading/testing, direct connection is widely used and accepted.
