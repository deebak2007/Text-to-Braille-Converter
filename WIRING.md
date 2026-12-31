# Wiring Guide

## Arduino UNO connections

| Module | Signal | Arduino pin |
|---|---|---|
| Keypad | R1 | A2 |
| Keypad | R2 | A1 |
| Keypad | R3 | A0 |
| Keypad | R4 | D13 |
| Keypad | C1 | D12 |
| Keypad | C2 | D8 |
| Keypad | C3 | D7 |
| Keypad | C4 | D4 |
| I2C LCD | SDA | A4 |
| I2C LCD | SCL | A5 |
| I2C LCD | VCC | 5V |
| I2C LCD | GND | GND |
| Servo 1 / Dot 1 | Signal | D3 |
| Servo 2 / Dot 2 | Signal | D5 |
| Servo 3 / Dot 3 | Signal | D6 |
| Servo 4 / Dot 4 | Signal | D9 |
| Servo 5 / Dot 5 | Signal | D10 |
| Servo 6 / Dot 6 | Signal | D11 |

## Power
- External regulated supply +5V → all servo red wires.
- External supply GND → all servo brown/black wires.
- External supply GND → Arduino GND (common ground).
- Arduino powered separately through USB.
- LCD VCC/GND → Arduino 5V/GND.
- Never connect the external servo supply +5V directly to Arduino 5V while USB is connected.

## Keypad layout
```text
       C1  C2  C3  C4
R1      1   2   3   A
R2      4   5   6   B
R3      7   8   9   C
R4      *   0   #   D
```
Keypad ribbon pin order varies by manufacturer; confirm the actual row/column order.
