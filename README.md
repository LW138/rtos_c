# RTOS Project (STM32L475)

This repository contains an embedded real-time operating system (RTOS) project targeting the **STM32L475VGTX** microcontroller.

## Requirements
- Implementation of a preemptive, priority-based scheduler
- Support for tasks, semaphores/mutexes (blocking/non-blocking), delay functions, and message queues.
- SystemView instrumentation for monitoring task states, scheduler events, and idle times.
- Integration of a custom driver for the MP34DT01 microphone.
- Development of peak detection with adjustable threshold value (RMS calculation, filtering).
- Communication and control of peak detection and error transmission via defined MQTT topics.
- Use of WiFi and MQTT (Paho Embedded C) for data transmission of detected peaks and status information.

## Project Structure
- `Core/`: Core include and source files of the RTOS.
- `Drivers/`: Drivers for the STM32L475VGTX.
- `MQTTClient-C/`: C MQTT client library.
- `MQTTPacket/`: MQTT protocol library.
- `RTT/`: Real-Time Transfer (RTT) library for SEGGER SystemView debugging.
- `SystemView/`: SEGGER libraries for debugging and system monitoring.
- `WiFi/`: WiFi driver implementation.

## Build Instructions
1. Open the project in STM32CubeIDE.
2. Make sure the STM32L475VGTX is selected as the target device.
3. Build the project using the IDE's build functionality. Screenshots of the IDE configuration can be found in the `docu/` directory.
4. You can also use CLion and CMake. For that, set up a Debug Server and a Toolchain in CLion settings.

## Build with CMake/CLion

Alternatively, you can build the project with CLion and CMake:
1. Open the project in CLion.
2. Set up a debug server and toolchain as described in `Docu/CLion Config/`.
3. Build the project with CMake (`cmake . && make`).

## Testing
There are several test scenarios implemented in the `Core/Src/Test` directory. 
You can run these tests to verify the functionality of the RTOS and its components.
You will need Segger SystemView to visualize the test results.

Recorded test results are available in the `docu/` directory for reference.

## Documentation
Documentation for the project is available in the `docu/` directory. It includes:
- System architecture diagrams
- Component descriptions
- Test results and analysis
- Configuration details for STM32CubeIDE

## MQTT Test Commands
1. Send new threshold: `$ mosquitto_pub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/set/treshold" -m "1000"`
2. Send threshold request: `$ mosquitto_pub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/get/treshold" -m ""`
3. Get threshold: `$ mosquitto_sub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/treshold" -v`
4. Get peaks: `$ mosquitto_sub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/peakdetected" -v`
5. Get status: `$ mosquitto_sub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/status" -v`

## Notes
- Ensure in WiFi settings that devices can communicate with each other if you use MQTT over WiFi and have a MQTT broker running on the same network.
- Make sure that the MQTT IP address is set.

## Contribution & Issues

This project is open source and can be freely used. Feel free to open issues or submit pull requests to contribute improvements or new features.

## License

This project is licensed under the MIT License. See the `LICENSE` file for details.
