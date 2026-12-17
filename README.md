# Pico Ultrasonic Proximity Alert

An HC-SR04 ultrasonic sensor measures distance with a Raspberry Pi Pico. An LED turns on when an object is closer than 30 cm.

![Circuit](images/circuit.jpg)

## Components
- Raspberry Pi Pico
- HC-SR04 ultrasonic sensor
- LED (any color)
- 220 Ω resistor (for the LED)
- 2 × 2.2 kΩ resistors (voltage divider for Echo)
- Breadboard and jumper wires

## Wiring

| Component | Pico pin |
|---|---|
| HC-SR04 VCC | Pin 40 (VBUS, 5V) |
| HC-SR04 GND | GND |
| HC-SR04 Trig | GP3 |
| HC-SR04 Echo | GP2 (through voltage divider) |
| LED (+) via 220 Ω | GP15 |
| LED (−) | GND |

**Voltage divider:** The Echo pin outputs 5V but the Pico GPIO is 3.3V only, so Echo goes through two resistors in series to GND, and GP2 connects to the middle point.

## How it works
1. The Pico sends a 10 µs pulse on Trig.
2. The sensor sends an ultrasonic burst and raises Echo for as long as the sound takes to return.
3. The Pico measures that time with `pulseIn()` and calculates the distance:
   `distance (cm) = time (µs) × 0.0343 / 2`
4. If the distance is below 30 cm, the LED turns on.

## Setup
1. Install Arduino IDE.
2. Add the board package URL in Preferences:
   `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json`
3. Install **Raspberry Pi Pico/RP2040** in Boards Manager.
4. Select the board **Raspberry Pi Pico**, connect the Pico, upload `proximity_alert.ino`.
5. Open Serial Monitor at **115200** baud to see readings.

## Demo
Hand closer than 30 cm: LED on. Farther: LED off.

## What I learned
- The HC-SR04 needs 5V, and its Echo signal must be reduced to 3.3V for the Pico.
- Arduino code uses GPIO numbers, not physical pin numbers.
- A resistor is always needed with an LED.

## Future improvements
- Buzzer that beeps faster as the object gets closer
- OLED display for the distance
- Hysteresis and averaging to stop flicker near 30 cm
