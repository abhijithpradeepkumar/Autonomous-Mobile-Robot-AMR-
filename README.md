# Autonomous Mobile Robot (AMR)

A four-wheel, skid-steer robot that senses its surroundings with a 2D LiDAR, avoids obstacles on its own, and can be driven and monitored from a browser. An ESP32 handles the motors, and ROS 2 Jazzy on an Arduino Ventuno Q handles perception, decisions and supervision.

![The AMR on its test stand beside a laptop running ROS 2 keyboard teleop](docs/amr.jpg)

## Status

| Area | State |
| --- | --- |
| ESP32 motor control, serial commands and 400 ms failsafe | Working, tested on the robot |
| Manual and autonomous driving | Demonstrated on the floor with real obstacles |
| Reactive LiDAR obstacle avoidance | Demonstrated on the floor; latest revision in testing |
| Browser dashboard and live LiDAR view | Demonstrated from a laptop over SSH |
| Reverse-and-turn recovery, new distance thresholds | In testing |
| Onboard camera streaming | Planned, not yet confirmed alongside the LiDAR |
| SLAM and global path planning | Planned |

Navigation is currently **reactive**: the robot responds to what the LiDAR sees now. It does not build a map or plan a route.

## Architecture

```mermaid
flowchart LR
    L[RPLIDAR A1] --> D[sllidar_node]
    D -->|/scan| O[obstacle_avoidance]
    D -->|/scan| W[web_radar]
    O -->|/cmd_vel_auto| S[robot_supervisor]
    B[Browser dashboard] <--> S
    S -->|/cmd_vel| M[motor_bridge]
    M -->|USB serial| E[ESP32]
    E -->|PWM| T[4 x BTS7960, 4 x motors]
```

| Node | Responsibility |
| --- | --- |
| `sllidar_node` | RPLIDAR driver, publishes `/scan` |
| `obstacle_avoidance` | Checks front, left, right and rear distances and proposes a movement |
| `robot_supervisor` | Manual, autonomous and stop modes, command arbitration, dashboard |
| `motor_bridge` | Sends the approved command to the ESP32 |
| `web_radar` | Live LiDAR view in the browser |

## Hardware

| Part | Used for |
| --- | --- |
| Arduino Ventuno Q | Main computer, ROS 2 Jazzy |
| ESP32 DevKit | Motor controller |
| 4 × PG36M555 12 V geared motors | Drive |
| 4 × BTS7960 | Motor drivers |
| ME-37 encoders | Wheel feedback (not read by the current firmware) |
| RPLIDAR A1 | 360° laser scan |
| Zebronics USB webcam | Planned video feed |

Approximate dimensions: 450 × 450 mm chassis including skirts, 320 mm track, 85 mm wheels.

## Repository contents

| Path | Contents |
| --- | --- |
| [`firmware/esp32_motor_controller`](firmware/esp32_motor_controller/esp32_motor_controller.ino) | ESP32 motor controller sketch |
| `docs/` | Photo |

The ROS 2 package that runs on the robot has not been published here yet.

## Motor controller

Open the sketch in the Arduino IDE with the ESP32 board package installed, select your ESP32 board and port, and upload. **Lift the wheels off the ground for the first test.**

Send single characters over USB serial at 115200 baud:

| Command | Action |
| --- | --- |
| `F` / `B` | Forward / backward |
| `L` / `R` | Rotate left / right in place |
| `S` | Stop |

Repeat a movement command more often than every 400 ms. If commands stop arriving, the ESP32 stops the motors and prints `FAILSAFE: MOTORS STOPPED`. PWM duty is set by `motorSpeed` (100 of 255), and each wheel's direction by its `*_DIR` constant.

| Motor | RPWM pin | LPWM pin |
| --- | --- | --- |
| Front left | 25 | 26 |
| Rear left | 27 | 14 |
| Front right | 32 | 33 |
| Rear right | 18 | 19 |
