# LoRa E32 Simple Communication

This project demonstrates simple communication between two LoRa E32 modules using fixed transmission mode with Arduino.

## Features
- Send and receive short messages.
- Configurable module address and channel.
- Compatible with E32 30d modules.

## Wiring
- Arduino pins 2,3 → LoRa RX/TX
- Arduino pins 10,11 → Serial monitor
- M0, M1 pins → Module mode configuration

## Usage
1. Set unique `ADDRESS` for each module.
2. Set common `CHANNEL`.
3. Upload sender code to one Arduino and receiver code to another.
4. Open Serial Monitor on receiver to see messages.
