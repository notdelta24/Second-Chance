# Second Chance: Rise to Rescue

An Arduino-controlled model of a movable pool-floor platform, built as a student engineering project at Mesivta Ateres Yaakov.

The project explores a mechanical platform that can be raised toward the water surface. The implemented model uses two buttons, four servo outputs, a buzzer, and an LED. It does not detect swimmers or activate automatically.

## How it works

The controller reads separate raise and lower buttons and commands two pairs of servos in opposite directions to drive the platform mechanism.

The presentation describes a gear-and-toothed-belt assembly with custom 3D-printed components and a perforated platform to allow water through.

The sketch sends servo commands of 0, 90, and 180. Its comments treat 90 as stop and the other values as opposing rotation directions, indicating an intended continuous-rotation servo configuration. Actual behavior depends on the servo hardware and calibration.

## Features

- Four coordinated servo outputs, with one pair reversed relative to the other
- Separate raise and lower controls
- Button-state handling with a 50 ms interval check
- Buzzer and LED activated during the raising state
- Serial status messages at 9600 baud

## Hardware and pin assignments

| Component | Arduino pin |
|---|---|
| Raise button | D6 |
| Lower button | D7 |
| Servo 1 signal | D9 |
| Servo 2 signal | D10 |
| Servo 3 signal, reversed commands | D11 |
| Servo 4 signal, reversed commands | D12 |
| Buzzer | D8 |
| LED | D2 |

The buttons use `INPUT_PULLUP`, so a conventional button connection is between its input pin and GND.

Servo power requirements, power distribution, and mechanical dimensions are not specified in the recovered sketch. Use specifications appropriate to the actual hardware and a shared signal ground.

Additional mechanical parts include gears, toothed belts, platform supports, an enclosure/model pool, and custom 3D-printed components.

## Software and setup

The sketch uses Arduino C++ and the `Servo.h` library.

1. Open `SecondChance.ino` in Arduino IDE.
2. Install the Servo library if it is not already available.
3. Select the appropriate board and serial port.
4. Check pin assignments, servo type, neutral calibration, and power requirements against your hardware.
5. Compile and upload the sketch.
6. Open Serial Monitor at 9600 baud to inspect movement-state messages.

## Behavior of the archived code

The recovered logic starts raising or lowering when the corresponding button changes to HIGH. With the configured pull-ups and conventional wiring, this occurs on release.

A LOW transition clears that button's movement flag. Movement can therefore remain active after release; this is not a conventional hold-to-run controller.

The code does not include position feedback, end-stop detection, automatic travel limits, or swimmer detection. Its debounce logic checks elapsed time between accepted transitions rather than requiring an input to remain stable for a full interval.

## Source preservation

The source was extracted from the project's Google Slides presentation.

The slide repeated an identical `setup()` definition twice; the duplicate was removed so the file contains one `setup()` and one `loop()`. The remaining control logic and original comments have been preserved.

The extracted sketch has not been compile-tested with an Arduino toolchain or revalidated on the original hardware.

## Future ideas from the presentation

- Wearable sensors for automatic activation
- Camera-based detection
- Voice commands
- Weight-sensor-based retraction

These were proposed extensions, not features implemented in the recovered code.

## Team and credits

The original presentation credits:

- **Adam Babayev:** Project Designer/Engineer and Visual Creator
- **Yacov Goldblatt:** Programmer

## Project presentation

[Second Chance project slides](https://docs.google.com/presentation/d/1HdZEVDVzsPkx5RXvX5FAvwB83M0_VwlcPyNuepkgUkY/edit?usp=sharing)

## Project scope

This is a student demonstration model, not a validated life-safety system. The presentation and recovered code do not establish suitability for use with people in a pool.
