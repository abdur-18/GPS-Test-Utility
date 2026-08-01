/*
 * GPS Test Utility
 * 
 * Simple utility to read raw NMEA sentences from a NEO-6M GPS module
 * and print them to the Serial Monitor.
 * 
 * Hardware Connections:
 * - GPS TX  -> Arduino Pin 4 (SoftwareSerial RX)
 * - GPS RX  -> Arduino Pin 3 (SoftwareSerial TX)
 * - GPS VCC -> 5V
 * - GPS GND -> GND
 */

#include <SoftwareSerial.h>

// Define GPS module connections
// RX on pin 4 (connect to GPS TX)
// TX on pin 3 (connect to GPS RX)
SoftwareSerial gpsSerial(4, 3); 

void setup() {
  // Initialize Serial Monitor for debugging
  Serial.begin(9600);          
  
  // Initialize GPS module communication
  // Most NEO-6M modules default to 9600 baud
  gpsSerial.begin(9600);       
  
  Serial.println("--- GPS Test Utility Started ---");
  Serial.println("Reading raw GPS NMEA sentences...");
  Serial.println("Waiting for GPS data...\n");
}

void loop() {
  // Check if data is available from the GPS module
  while (gpsSerial.available()) {
    // Read the character from the GPS
    char c = gpsSerial.read();
    
    // Print the raw NMEA character to Serial Monitor
    Serial.print(c);           
  }
}
