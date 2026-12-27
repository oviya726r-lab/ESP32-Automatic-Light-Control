# ESP32 Automatic Light Control – Level 2

## Project Overview
This project uses an ESP32 and an LDR sensor to automatically control an LED based on the surrounding light intensity.

In Level 2, the project is improved using **non-blocking code with millis()** instead of delay().

## Components Used
- ESP32
- LDR Sensor
- LED
- Connecting wires

## Working Principle
- The LDR sensor detects the surrounding light intensity.
- ESP32 reads the LDR value every 500 milliseconds.
- If the LDR value is below 2000, the LED turns ON.
- Otherwise, the LED turns OFF.
- The LDR value is displayed in the Serial Monitor every 1500 milliseconds.

## Non-Blocking Implementation
The previous version used delay(500), which paused the main loop.

In this version, millis() is used to manage two independent timing tasks:
1. LDR reading and LED control every 500 ms.
2. Serial Monitor printing every 1500 ms.

Separate timer variables are used for each task. This allows the ESP32 to perform multiple tasks without waiting for a delay.

## How to Run
1. Open the Wokwi simulation.
2. Start the simulation.
3. Open the Serial Monitor.
4. Change the LDR light intensity.
5. Observe the LED response and LDR readings.

## Wokwi Simulation
[Click here to view and run the ESP32 simulation](https://wokwi.com/projects/484485219352688641)

## Level 2 Learning Outcomes
- Understanding millis()
- Implementing non-blocking code
- Using independent software timers
- Managing tasks at different intervals
- Controlling an LED using an LDR sensor

## Internship Task
UpStartInterns – Embedded Systems and IoT Internship

**Level 2: Timers and Non-Blocking Code**
