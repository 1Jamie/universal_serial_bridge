
// Universal Serial Bridge
// Use this sketch on an ESP32 or other Arduino-compatible board to act as a USB-to-TTL converter.

#include <Arduino.h>

// Define the pins connected to the Target Device
// Adjust these based on your Bridge board and wiring formatting
// For example:
// Bridge GPIO 18 (TX) -> Target RX
// Bridge GPIO 17 (RX) -> Target TX
// Note: Some boards interpret TX/RX labels differently.
// If it fails, swap the wires.
#define TARGET_RX_PIN 18 // Connect to Target TX
#define TARGET_TX_PIN 17 // Connect to Target RX

// Baud rate for communications (Default: 115200)
#define BAUD_RATE 115200

void setup() {
  // USB Serial (PC <-> Bridge)
  Serial.begin(BAUD_RATE);

  // UART1 (Bridge <-> Target)
  // RX, TX
  Serial1.begin(BAUD_RATE, SERIAL_8N1, TARGET_RX_PIN, TARGET_TX_PIN);

  Serial.println("\nSerial Bridge Started");
  Serial.println("Connect Bridge Pins to Target Device:");
  Serial.printf("Bridge GPIO %d (RX) <-> Target TX\n", TARGET_RX_PIN);
  Serial.printf("Bridge GPIO %d (TX) <-> Target RX\n", TARGET_TX_PIN);
  Serial.println("Remember to set the Target into Bootloader Mode if flashing!");
}

void loop() {
  // Forward from PC to Target
  if (Serial.available()) {
    Serial1.write(Serial.read());
  }

  // Forward from Target to PC
  if (Serial1.available()) {
    Serial.write(Serial1.read());
  }
}
