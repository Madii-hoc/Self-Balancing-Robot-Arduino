# 🤖 Self Balancing Robot - Arduino

![Self Balancing Robot](self_balancing_robot.jpeg)

## 📌 Overview
A **Self Balancing Robot** built using **Arduino UNO**, **MPU6050 gyroscope/accelerometer**, and a **PID controller**. The robot continuously reads tilt angle from the MPU6050 sensor and adjusts motor speeds via the L298N motor driver to maintain upright balance in real time.

---

## 🖼️ Circuit Diagram
![Circuit Diagram](Circuit_diagram.png)

## 🔌 Circuit Connections
![Connections](connections.png)

---

## ⚙️ Pin Connections

### L298N Motor Driver → Arduino
| L298N | Arduino |
|-------|---------|
| ENA | D9 |
| ENB | D10 |
| IN1 | D5 |
| IN2 | D6 |
| IN3 | D7 |
| IN4 | D8 |
| 12V | VIN |
| GND | GND |

### MPU6050 → Arduino
| MPU6050 | Arduino |
|---------|---------|
| VCC | 5V |
| GND | GND |
| SCL | A5 |
| SDA | A4 |
| INT | D2 |

### Battery → L298N
| Battery | L298N |
|---------|-------|
| 7.45V - 12V | 12V |
| GND | GND |

### L298N → Gear Motors
| L298N | Motor |
|-------|-------|
| OUT1 | DC Motor +ve |
| OUT2 | DC Motor -ve |
| OUT3 | DC Motor +ve |
| OUT4 | DC Motor -ve |

---

## 🧠 How It Works
1. **MPU6050** reads the tilt angle of the robot using accelerometer + gyroscope
2. **PID Controller** calculates the correction needed based on the error (tilt from vertical)
3. **L298N Motor Driver** adjusts the motor speeds accordingly
4. Robot continuously corrects itself to stay balanced ⚖️

---

## 🛠️ Hardware Components
| Component | Quantity |
|-----------|----------|
| Arduino UNO | 1 |
| MPU6050 (Gyro + Accelerometer) | 1 |
| L298N Motor Driver | 1 |
| DC Gear Motors | 2 |
| Wheels | 2 |
| AA Battery / Li-ion (7.4V-12V) | 1 |
| 3D Printed / Acrylic Frame | 1 |
| Jumper Wires | Multiple |

---

## 📁 Project Files
| File | Description |
|------|-------------|
| `Self_Balancing_Robot.ino` | Main Arduino sketch |
| `sketch_apr6a.ino` | Test/tuning sketch |
| `Circuit_diagram.png` | Circuit diagram |
| `connections.png` | Pin connection chart |
| `self_balancing_robot.jpeg` | Robot photo |
| `libraries/MPU6050/` | MPU6050 sensor library |
| `libraries/PID/` | PID controller library |
| `libraries/LMotorController/` | Motor controller library |
| `libraries/I2Cdev/` | I2C communication library |

---

## 📚 Libraries Used
| Library | Purpose |
|---------|---------|
| MPU6050 | Read gyro/accelerometer data |
| PID_v1 | PID control algorithm |
| LMotorController | Control DC motors via L298N |
| I2Cdev | I2C device communication |

---

## ▶️ How to Run
1. Clone this repository:
```bash
   git clone https://github.com/yourusername/Self-Balancing-Robot-Arduino.git
```
2. Copy the `libraries/` folders into your Arduino libraries directory:
   - **Windows:** `Documents/Arduino/libraries/`
   - **Mac/Linux:** `~/Arduino/libraries/`
3. Open `Self_Balancing_Robot.ino` in **Arduino IDE**
4. Select Board: **Arduino UNO** and correct COM port
5. Upload the code ✅

---

## 🔧 PID Tuning Tips
- **Kp** – Increases response speed (too high = oscillation)
- **Ki** – Removes steady-state error
- **Kd** – Dampens oscillations
- Start with Kd=0, Ki=0, tune Kp first, then Kd, then Ki

---


## 👤 Author
**BATTA MADHAV SAIRAM**
- GitHub: [@Madii-hoc](https://github.com/Madii-hoc)
