<div align="center">

# 🤖 Line Follower Robot

**A 3-sensor autonomous robot that tracks a black line using Arduino, IR sensors and PWM motor control.**

![Arduino](https://img.shields.io/badge/Arduino-Uno-00979D?logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Status](https://img.shields.io/badge/Status-Work%20in%20progress-orange)
![Sensors](https://img.shields.io/badge/Sensors-3x%20IR-red)

<!-- TODO: replace with your best photo or a GIF of the robot running -->
<img src="images/robot.jpg" width="600" alt="Line follower robot">

[▶ Watch the demo](#) · [Wiring](#-wiring) · [How it works](#-how-it-works) · [Roadmap](#-roadmap)

</div>

---

## 🎯 Goal

Build a robot from scratch that can follow a line **smoothly and reliably**, and understand every layer of it: sensors, motor driver, control logic and tuning. This is my first electronics project, built step by step: simulation first, then hardware, then optimization.

## ✨ Features

- **3-sensor detection** (left / middle / right) for fast error detection
- **Smooth steering:** the inner wheel slows down instead of stopping, which reduces oscillation
- **Line recovery:** remembers the last side the line was seen and keeps turning toward it
- **Interrupt-based reaction:** pin-change interrupts (`PCINT2`) react the moment a sensor changes
- **Easy tuning:** `BaseSpeed`, `SoftTurn` and `HardSpeed` can be changed at the top of the code

## 🧠 How it works

```mermaid
flowchart LR
    A[IR sensors<br/>Left · Middle · Right] --> B[Arduino Uno<br/>Decision logic]
    B --> C[L298N driver<br/>PWM speed control]
    C --> D[Left motor]
    C --> E[Right motor]
```

| Left | Middle | Right | Robot state | Action |
|:---:|:---:|:---:|---|---|
| ⚪ | ⚫ | ⚪ | Centered | Go straight |
| ⚫ | ⚫ | ⚪ | Slightly off | Gentle left correction |
| ⚪ | ⚫ | ⚫ | Slightly off | Gentle right correction |
| ⚫ | ⚪ | ⚪ | Far off | Strong left turn |
| ⚪ | ⚪ | ⚫ | Far off | Strong right turn |
| ⚪ | ⚪ | ⚪ | Line lost | Keep turning toward the last side |

## 🔧 Hardware

| Component | Quantity | Role |
|---|:---:|---|
| Arduino Uno | 1 | Brain of the robot |
| IR sensor module (TCRT5000 type) | 3 | Detect black vs. white |
| L298N motor driver | 1 | Controls motor direction and speed |
| DC gear motors + wheels | 2 | Movement |
| Battery pack | 1 | Power |
| Chassis + caster wheel | 1 | Structure |

## 🔌 Wiring

| Part | Arduino pin |
|---|:---:|
| Left sensor | D2 |
| Right sensor | D3 |
| Middle sensor | D4 |
| ENA (left motor speed) | D5 (PWM) |
| IN1 / IN2 | D7 / D8 |
| ENB (right motor speed) | D6 (PWM) |
| IN3 / IN4 | D9 / D10 |

<!-- TODO: add your wiring diagram: ![Wiring](images/wiring.png) -->

## 🗂 Code versions

| File | Description |
|---|---|
| `line_follower.ino` | Basic version: simple polling logic |
| `line_follower_smooth.ino` | Gentle corrections to reduce oscillation |
| `line_follower_interrupt.ino` | Reacts to sensors using pin-change interrupts |

## 🐞 Problems I faced and how I solved them

> This is the most important section: it shows how I think, not only what I built.

| Problem | Cause | Fix |
|---|---|---|
| Robot ignored the line | Sensor polarity was reversed (HIGH on black, not LOW) | Tested sensors with the Serial Monitor, then swapped `black` / `white` |
| Strong oscillation (zig-zag) | One wheel stopped completely on every correction, so the robot overshot | Gentle corrections with `SoftTurn`, lower `BaseSpeed` |
| Robot stopped when it left the line | No recovery logic | Added `lastDir` memory to turn back toward the line |
| <!-- TODO: add your own problem --> | | |

## 📊 Results

<!-- TODO: fill with your real numbers, for example: -->
- Max stable speed: **[X] cm/s**
- Handles curves up to: **[X] cm radius**
- Track tested: **[describe your track]**

## 🛣 Roadmap

- [x] Simulate and wire the circuit
- [x] Basic line following
- [x] Reduce oscillation with gentle steering
- [x] Interrupt-based sensor reading
- [ ] **PID control** for smooth, fast tracking
- [ ] 5-sensor array for sharper curves and intersections
- [ ] Speed measurement with encoders
- [ ] Custom PCB

## 🚀 Run it yourself

1. Wire the robot as shown above.
2. Open a `.ino` file in the Arduino IDE and select **Arduino Uno**.
3. If the robot reacts the opposite way, swap `black` and `white` in the code.
4. Upload, place the robot on a black line (about 2 to 3 cm wide) and power the motors.

## 👤 Author

**Ouelaa Mohamed Said**, electronics student, passionate about robotics.
[LinkedIn](#) · [GitHub](#)

---

<div align="center">⭐ If you like this project, give it a star!</div>
