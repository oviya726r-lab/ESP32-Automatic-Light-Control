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


## Level 3 – Network-Connected ESP32 Device

### Project Description
This project uses an ESP32 and an LDR sensor to monitor light intensity and publish sensor readings through Wi-Fi using MQTT.

### Components
- ESP32
- LDR sensor
- LED
- Wokwi Simulator

### Technologies
- Arduino C++
- Wi-Fi
- MQTT
- HiveMQ Public Broker

### MQTT Configuration
- Broker: `broker.hivemq.com`
- Port: `1883`
- Topic: `upstartinterns/esp32/ldr/oviya726r`

### Features
- Reads LDR values every 500 milliseconds.
- Controls an LED based on the LDR reading.
- Publishes sensor readings using MQTT.
- Reconnects to Wi-Fi and MQTT when disconnected.
- Stores readings in a temporary buffer when offline.
- Sends buffered readings after reconnection.

### Testing
The project was tested using the Wokwi simulator and HiveMQ WebSocket Client. Incoming MQTT messages were successfully received.

Example message:

```json
{"ldr":1001}
```

### Offline Buffer
- Buffer capacity: 20 readings.
- Buffered readings are sent after reconnection.
- Buffer is stored in RAM and is cleared when the ESP32 restarts.

### How to Run
1. Open the Wokwi project.
2. Install the PubSubClient library.
3. Start the simulation.
4. Open the Serial Monitor.
5. Connect to the HiveMQ public broker.
6. Subscribe to the MQTT topic listed above.
7. Observe incoming LDR readings.




### System Architecture

```mermaid
flowchart TD
    A[LDR Sensor] --> B[ESP32]
    B --> C[Wi-Fi]
    C --> D[MQTT Broker - HiveMQ]
    D --> E[Node-RED Dashboard]
    E --> F[LDR Value Gauge]
    E --> G[LED ON/OFF Status]
    E --> H[MQTT Connection Status]
    E --> I[LDR History Chart]
    B --> J[LED]
```

    
    
    ## Level 4 – Dashboard Integration

This project uses an ESP32 and LDR sensor to monitor light intensity.

### Features
- Live LDR value monitoring.
- LED ON/OFF status.
- MQTT connection status.
- Real-time LDR history chart.

### Technologies Used
- ESP32
- LDR Sensor
- Arduino IDE
- Wi-Fi
- MQTT (HiveMQ)
- Node-RED Dashboard 2.0

### Dashboard Evidence

![ESP32 Level 4 Dashboard](level4_dashboard_evidence.png)

## Power and Reliability Considerations

- ESP32 can be powered using a USB supply.
- Sensor readings are collected at regular intervals.
- MQTT automatically reconnects when the connection is interrupted.
- Offline readings are temporarily stored in RAM and published after reconnection.
- The offline buffer has a capacity of 20 readings.
- For real-world deployment, suitable power management and secure MQTT communication are recommended.

  ## Security Considerations

- The project uses a public MQTT broker for demonstration.
- No private passwords or API keys are stored in the public GitHub repository.
- Wokwi uses the demo Wi-Fi network.
- For real-world deployment, MQTT authentication and TLS encryption should be enabled.
- Dashboard access should be protected with authentication.


  ## Project Workflow

1. The LDR sensor detects the surrounding light intensity.
2. ESP32 reads the analog sensor value.
3. ESP32 controls the LED based on the light threshold.
4. ESP32 sends sensor readings through Wi-Fi using MQTT.
5. HiveMQ receives the published sensor data.
6. Node-RED processes the MQTT messages.
7. The dashboard displays live sensor values, LED status, MQTT status and LDR history.


## How to Run the Dashboard

1. Install Node.js.
2. Install Node-RED.
3. Install the FlowFuse Dashboard 2.0 package.
4. Start Node-RED.
5. Import the `flows.json` file.
6. Deploy the flow.
7. Open http://localhost:1880/dashboard/ in a browser.




