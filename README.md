# Dual Axis Solar Tracker

**By DigiTech Dynamo**

An Arduino-based dual-axis solar tracking system. Four LDR sensors measure light from four directions. The Arduino compares the sensor readings and adjusts two servo motors to orient the tracker toward the brighter direction. A 16x2 I2C LCD displays the servo positions, and a buzzer beeps when the tracker moves.

## Features

- Dual-axis tracking (horizontal and vertical)
- Four LDR light sensors
- Two servo motors
- 16x2 I2C LCD (address `0x27`)
- Buzzer movement indication
- Low-light hold mode
- Servo software limits: 20° to 160°

## Hardware

- Arduino Uno or compatible board
- 4 × LDR
- 4 × 10 kΩ resistors (one voltage divider per LDR)
- 2 × hobby servo motors
- 1 × 16x2 LCD with I2C backpack
- 1 × buzzer
- Breadboard and jumper wires
- Regulated 5 V supply suitable for the servos

## Wiring

See [`docs/PIN_CONNECTIONS.md`](docs/PIN_CONNECTIONS.md) and [`docs/Circuit_Diagram.png`](docs/Circuit_Diagram.png).

### Pin summary

| Part | Arduino pin |
|---|---|
| Horizontal servo signal | D10 |
| Vertical servo signal | D9 |
| Buzzer signal | D8 |
| Top-left LDR divider output | A2 |
| Top-right LDR divider output | A1 |
| Bottom-left LDR divider output | A3 |
| Bottom-right LDR divider output | A0 |
| I2C LCD SDA (Uno) | A4 |
| I2C LCD SCL (Uno) | A5 |

## Arduino libraries

Install these libraries using Arduino IDE Library Manager:

- Servo (normally included with Arduino AVR core)
- LiquidCrystal_I2C (choose a compatible library that supports `init()` and `backlight()`)

`Wire` is included with the Arduino platform.

## Uploading the code

1. Open `Solar_Tracker.ino` in Arduino IDE.
2. Select **Tools → Board → Arduino Uno** (or your compatible board).
3. Select the correct port under **Tools → Port**.
4. Install `LiquidCrystal_I2C` if it is not already installed.
5. Click **Verify**, then **Upload**.
6. If the LCD stays blank, check its I2C address and contrast adjustment.

## Important power and wiring notes

- Do **not** power two servos from the Arduino Uno 5 V pin. Use a separate regulated 5 V supply with enough current for the servos.
- Connect the external servo supply GND to Arduino GND (common ground).
- Connect each servo's signal wire to its assigned digital pin; verify the servo wire colors from its datasheet.
- Build each LDR as a voltage divider: connect the LDR and 10 kΩ resistor in series between 5 V and GND, and connect their midpoint to the assigned analog input. The order of LDR and resistor determines whether the reading rises or falls with brighter light; if tracking moves in the wrong direction, verify sensor orientation and divider polarity.
- Check servo direction and mechanical travel before attaching the tracker panel. Keep the mechanism clear of obstructions.
- The `totalLight < 250` threshold depends on the LDR divider arrangement and ambient light. It may need calibration for your hardware.

## Current code behavior

At startup, both servos are commanded to 90°. The sketch reads four analog inputs, pauses tracking when the combined reading is below 250, compares top/bottom and left/right averages, and changes servo positions by one degree per loop. The LCD shows X, Y, and the average of the two servo angles.

## Repository contents

```text
Dual-Axis-Solar-Tracker/
├── Solar_Tracker.ino
├── README.md
├── LICENSE
├── .gitignore
└── docs/
    ├── Circuit_Diagram.png
    ├── PIN_CONNECTIONS.md
    └── COMPONENTS_LIST.md
```

## Project credit

Project documentation prepared for **DigiTech Dynamo**. Update this README with your own build photos, test results, and any improvements you make.
