# SPI_MAX7219
# STM32 SPI MAX7219 + EEPROM Interface

## Overview
This project demonstrates SPI communication using STM32F401 with:
- MAX7219 LED driver
- SPI EEPROM (25LCxx)

The system reads data from EEPROM and displays digits on MAX7219.

---

## Features
- Register-level SPI programming
- MAX7219 display control
- EEPROM read operation
- No HAL (bare-metal)

---

## Hardware Required
- STM32F401 microcontroller
- MAX7219 module
- 7-segment display
- SPI EEPROM (25LCxx)
- Jumper wires

---

## Pin Configuration

| STM32 | Connection |
|------|-----------|
| PA5  | SCK       |
| PA6  | MISO      |
| PA7  | MOSI      |
| PA2  | MAX7219 CS|
| PA1  | EEPROM CS |

---

## Working
1. Initialize SPI1 in master mode
2. Configure MAX7219 registers
3. Send EEPROM read command (0x03)
4. Read data from address
5. Display digits on MAX7219

---
