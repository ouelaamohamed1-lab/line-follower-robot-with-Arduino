<div align="center">

# 🤖 Line Follower Robot

**An autonomous robot that tracks a black line using Arduino, IR sensors and PWM motor control.**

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

Build a robot from scratch that can follow a line **smoothly and reliably**, and understand every layer of it: sensors, motor driver, control logic and tuning.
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

> Building the robot taught me more through debugging than through the original design. These are the main issues and how I resolved them.

| # | Problem | Diagnosis | Solution |
|:-:|---|---|---|
| 1 | **Sensors returned no detection** | Incorrect wiring between the IR modules and the Arduino | Rechecked every connection against the schematic and tested each sensor separately with the Serial Monitor |
| 2 | **Damaged IR sensors** | The original sensor modules were burnt and no longer gave valid readings | Replaced them with new modules and verified the connections before powering the circuit again |
| 3 | **Code not working as expected** | Logic and sensor-polarity issues that only appeared on the real hardware | Debugged step by step over several iterations: tested sensors alone, then motors alone, then the full logic |
| 4 | **Left wheel not moving** | The left motor was running, but its motion was not reaching the wheel (a mechanical transmission fault, not an electrical one) | Isolated the problem by testing the motor without load, then fixed the connection between the motor and the wheel |
| 5 | **Unstable movement (zig-zag)** | Harsh corrections made the robot overshoot the line on every turn | Rewrote the steering logic for gradual corrections and lowered the base speed to give the sensors time to react |

### 💡 Key lessons
- Test each subsystem **separately** (sensors, motors, mechanics) before testing the whole robot.
- A working motor does not guarantee a moving wheel: always check the **mechanical** side too.
- Lower speed with smarter control often beats high speed with aggressive control.
- Double-check wiring **before** powering the circuit to protect components.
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
[LinkedIn](https://www.linkedin.com/in/ouelaa-mohamed-said-9b0317425/) · [GitHub](https://github.com/ouelaamohamed1-lab)

---

<div align="center">⭐ If you like this project, give it a star!</div>
