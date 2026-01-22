# Universal Serial Bridge

A simple transparent serial bridge that allows your ESP32 (or similar board) to act as a USB-to-TTL converter. This is particularly useful for flashing or debugging other microcontrollers (like the ESP32-C6, C3, or others) when you don't have a dedicated USB-TTL adapter handy.

## Features
- **Bi-directional communication**: Forwards data between USB Serial and a hardware UART.
- **High-speed support**: Configured for 115200 baud by default (can be increased).
- **Plug-and-play**: Minimal setup required.

## Quick Start

### 1. Wiring
Connect your Bridge board (e.g., ESP32-S3) to the Target device as follows:

| Bridge Device Pin | Function | Connect to Target | Description |
|-------------------|----------|-------------------|-------------|
| **RX Pin**        | RX       | **TX Pin**        | Bridge receives data from Target |
| **TX Pin**        | TX       | **RX Pin**        | Bridge sends data to Target |
| **GND**           | GND      | **GND**           | **Common ground is required!** |
| 3V3 / 5V          | Power    | VIN / 3V3         | Power the target if not self-powered |

> **Troubleshooting:** If you see no output or garbage data, try swapping the RX and TX wires.

### 2. Flashing the Bridge
1. Open the sketch in Arduino IDE or PlatformIO.
2. Select your board (e.g., ESP32-S3).
3. Upload the sketch.
4. Open the Serial Monitor at **115200 baud**.
5. You should see the "Serial Bridge Started" message.

### 3. Usage
- **For Flashing**: Close the Serial Monitor. Use `esptool` or Arduino IDE to upload code to the *Target* device, selecting the **Bridge's COM port**. (Ensure the target is in bootloader mode, e.g., hold BOOT/GPIO9 low while resetting).
- **For Debugging**: Keep the Serial Monitor open to view logs coming from the target device.

---

## Adapting for Other Boards

This code logic (USB Serial <-> Hardware Serial) is universal. Here is how to adapt it for other common boards.

### 1. ESP32 (Original, C3, S2, etc.)
The code works as-is, but you may need to change the pins.
- **Action**: Edit the `#define` lines at the top of the file to match your board's accessible pins.
```cpp
#define C6_RX_PIN  <YOUR_CHOSEN_RX_PIN>
#define C6_TX_PIN  <YOUR_CHOSEN_TX_PIN>
```
*Note: On ESP32, you can generally map `Serial1` to any spare GPIO pins.*

### 2. Arduino Mega, Leonardo, Micro, Zero (Multi-UART Boards)
These boards have dedicated hardware serial ports (`Serial1`) on specific pins. You cannot remap them arbitrarily like on ESP32, but they are more stable than SoftwareSerial.
- **Pins**: Look for pins labeled `TX1` and `RX1` on the PCB.
- **Code Changes**:
    - Remove the `C6_RX_PIN` / `C6_TX_PIN` arguments from `Serial1.begin()`.
    - Just use: `Serial1.begin(BAUD_RATE);`
    - Wire: Bridge RX1 -> Target TX, Bridge TX1 -> Target RX.

### 3. Arduino Uno R3, Nano, Mini (Single-UART Boards)
The standard **Arduino R3** only has one hardware serial port (connected to USB). To bridge to a second device, you must use **SoftwareSerial**.

**Steps to adapt:**
1. Install/Include `SoftwareSerial` library.
2. Pick two digital pins (e.g., 2 and 3) for RX/TX.
3. Connect Target TX to Pin 2, Target RX to Pin 3.

**Modified Code Example (`Uno_Bridge.ino`):**
```cpp
#include <SoftwareSerial.h>

// RX = Pin 2 (Connect to Target TX)
// TX = Pin 3 (Connect to Target RX)
SoftwareSerial mySerial(2, 3); 

void setup() {
  Serial.begin(115200); // USB Connection
  mySerial.begin(9600); // Target Connection (SoftwareSerial is slower)
  Serial.println("Uno R3 Bridge Started");
}

void loop() {
  if (Serial.available()) {
    mySerial.write(Serial.read());
  }
  if (mySerial.available()) {
    Serial.write(mySerial.read());
  }
}
```
> **Warning**: `SoftwareSerial` is not reliable at high speeds (115200+). It is great for reading logs at 9600 baud, but **flashing** chips (which often requires 115200-921600 baud) may fail or require lowering the upload speed significantly.
