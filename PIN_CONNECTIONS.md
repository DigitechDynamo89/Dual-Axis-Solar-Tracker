# Pin Connections

Board reference: Arduino Uno.

| Component | Connection |
|---|---|
| Horizontal servo signal (left-right) | D10 |
| Vertical servo signal (tilt) | D9 |
| Buzzer signal (+) | D8 |
| Top-left LDR divider midpoint | A2 |
| Top-right LDR divider midpoint | A1 |
| Bottom-left LDR divider midpoint | A3 |
| Bottom-right LDR divider midpoint | A0 |
| I2C LCD SDA | A4 |
| I2C LCD SCL | A5 |
| LCD VCC | 5 V |
| LCD GND | GND |

## Servo power

- Servo signal wires go to D10 and D9.
- Servo positive supply wires go to a separate regulated 5 V supply sized for both servos.
- Servo ground wires go to the external supply GND.
- Connect external supply GND to Arduino GND.

Do not connect the external 5 V supply positive output to the Arduino 5 V pin while the board is also powered from USB unless the power arrangement is specifically designed to prevent back-feeding. Keep the grounds common.

## LDR voltage dividers

Use one 10 kΩ resistor for each LDR. For each sensor, connect the LDR and resistor in series between 5 V and GND; connect the junction between them to the analog pin listed above. Use the same divider arrangement for all four sensors. The exact reading polarity depends on which side of the divider contains the LDR.

## Buzzer

Connect buzzer positive to D8 and negative to GND if it is a small active buzzer within the pin's current limits. For a larger buzzer, use a suitable transistor driver and follow its datasheet.
