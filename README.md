# Football robot

[![Compile](https://github.com/S-Aryan0/Football_Robot/actions/workflows/compile.yml/badge.svg)](https://github.com/S-Aryan0/Football_Robot/actions/workflows/compile.yml)

A fast two-wheel robot that plays football with a tennis ball, driven from a phone over Bluetooth. I designed and built the chassis in five days in February 2025, and the robot finished 2nd overall.

<img src="docs/driving.gif" width="400" alt="The robot driving and spinning on the pitch"> <img src="docs/robot.jpg" width="235" alt="The robot from above: aluminium frame, two wheels and a folded metal ball guide at the front">

The frame is bolted aluminium. The folded sheet-metal guide at the front traps the ball, so the robot can push it, turn with it and score.

## Controls

The phone runs the [Dabble](https://thestempedia.com/product/dabble) app in gamepad mode, with the joystick.

| Input | Robot |
| --- | --- |
| Joystick up or down | Forward or backward, as fast as you push |
| Square, Circle | Spin on the spot |

When it pulls away, the robot ramps up by one unit of speed every 10 ms for a smooth start. The ramp never blocks the controls, so letting go of the stick stops the robot at once.

## Wiring

![Phone to ESP32 over Bluetooth, then three pins to each side of a two-channel motor driver](docs/wiring.svg)

GPIO 12 also sets the flash voltage when the ESP32 starts. If the board will not boot with the motor driver connected, something is pulling that pin high.

## Run it

1. In the Arduino IDE, install **esp32 by Espressif** (version 3) from the Boards Manager and **DabbleESP32** from the Library Manager.
2. Open `football_robot/football_robot.ino`, choose **ESP32 Dev Module** and your port, and upload. If the sketch is too big, pick **Huge APP** under Tools > Partition Scheme.
3. In Dabble, connect to **Dev13** and open the gamepad.
4. Lift the wheels off the table for the first run, and check both directions and both spins.

## Tuning

| Setting | Value | What it changes |
| --- | --- | --- |
| `TOP_SPEED` | 119 | Speed at full stick, out of 255 |
| `TURN_SPEED` | 119 | Speed when spinning, out of 255 |
| `RAMP_STEP_MS` | 10 | How gently it pulls away. Higher is gentler. |

## Status

The robot ran on an earlier version of this code. This tidied version adds the non-blocking ramp and a set spin speed. It has been checked in simulation, and has not been run on the robot yet.

You can also [drive a 3D version and score with it in your browser](https://s-aryan0.github.io/#soccer).

## License

[MIT](LICENSE)
