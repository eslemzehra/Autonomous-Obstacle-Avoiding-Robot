#  Obstacle Avoiding Robot with Arduino

This project is an **autonomous obstacle-avoiding robot** developed using **Arduino** and an **ultrasonic distance sensor**.  
The robot detects obstacles in front of it and intelligently decides whether to stop, wait, and change direction.

---

## Project Features

- Ultrasonic sensor–based obstacle detection
- Non-blocking logic using `millis()` (no delay-based control)
- State-machine structure for clean decision making
- Dynamic turning duration based on obstacle distance
- Randomized direction selection (right / left)
- Modular and readable code structure

---

##  Hardware Components

- Arduino Uno (or compatible)
- HC-SR04 Ultrasonic Distance Sensor
- L298N / L293D Motor Driver
- DC Motors
- Robot chassis
- Jumper wires
- Power supply (battery)

---

## Pin Configuration

### Ultrasonic Sensor
| Component | Arduino Pin |
|---------|-------------|
| Trig    | 9           |
| Echo    | 10          |

### Motor Driver
| Motor | IN Pin |
|------|--------|
| Left Motor | IN1 → 2, IN2 → 3 |
| Right Motor | IN3 → 4, IN4 → 5 |

---

## Working Logic

1. Robot continuously measures the distance ahead.
2. If the distance is greater than the safe threshold, it moves forward.
3. When an obstacle is detected:
   - Robot stops
   - Waits briefly
   - Randomly selects a turning direction
   - Turns for a duration based on obstacle proximity
4. Continues moving forward after turning.

---

## Code Structure

- `mesafeOlc()` → Measures distance using ultrasonic sensor
- `ileriGit()` → Moves robot forward
- `dur()` → Stops motors
- `sagaDon()` / `solaDon()` → Turning functions
- State control handled using boolean flags and `millis()`

---

## Technologies Used

- Arduino C/C++
- Embedded Systems
- State Machine Logic
- Ultrasonic Sensing

---

## Demo (Optional)

Add robot images or demo videos inside the `images/` folder.

---

## Future Improvements

- PID-based line following
- Dual ultrasonic sensor for smarter navigation
- Obstacle mapping
- Bluetooth or Wi-Fi control
- ROS integration (advanced)

---

## Author

Eslem Zehra Eski
Biomedical Engineering Student  
Interested in Embedded Systems, Robotics and Autonomous Systems

---

## License

This project is licensed under the MIT License.
