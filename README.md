# LoRa E32 Arduino Communication

Point-to-point communication between two **EBYTE E32 LoRa modules** (E32-TTL-1W / E32 30D) on Arduino, using **fixed transmission mode**: each module has its own address, and messages are sent to a specific target address on a shared channel.

## Sketches

| File | Role | Address | Behaviour |
|---|---|---|---|
| `lora1.cpp` | Node 1 | `1` | Sends a struct (password + message) to node 2, then listens for a reply. It prints the reply only if the reply carries the expected password. |
| `lora2.cpp` | Node 2 | `2` | Sends a short message to node 1 every ~2 s |

Both sketches configure the module on boot: address, channel 20, 2.4 kbps air data rate, 30 dBm power, 9600 baud UART, fixed-transmission mode.

## Requirements

- 2 × Arduino (Uno/Nano)
- 2 × EBYTE E32 LoRa module (433 MHz, 30 dBm variants)
- The [`LoRa_E32`](https://github.com/xreef/LoRa_E32_Series_Library) library by Renzo Mischianti (install it from the Arduino Library Manager)

## Wiring

| Arduino pin | E32 pin |
|---|---|
| D2 | TX |
| D3 | RX |
| D5 | M0 |
| D4 | M1 |
| 5V / GND | VCC / GND |

Pins D10/D11 are reserved for a second `SoftwareSerial` port used for debugging.

> The 1 W (30 dBm) modules can draw a lot of current while transmitting. Power them from a stable supply and add a capacitor across VCC/GND if the module resets.

## Usage

1. Set a unique `ADDRESS` and the peer's `TARGET_ADDRESS` in each sketch.
2. Use the same `CHANNEL` (0–31) on both nodes.
3. Upload `lora1.cpp` to one board and `lora2.cpp` to the other. Rename them to `.ino` if you use the Arduino IDE.
4. Open the Serial Monitor at **9600 baud** on node 1 to see the received messages.
