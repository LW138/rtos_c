# RTOS Project (STM32L475)

This repository contains an embedded real-time operating system (RTOS) project targeting the **STM32L475VGTX** microcontroller.


## Requirements
- Implementation of a preemptive, priority-based scheduler
- Support for tasks, semaphores/mutexes (blocking/non-blocking), delay functions, and message queues.
- **Dynamic task priority changes at runtime** - Tasks can have their priorities modified during execution
- SystemView instrumentation for monitoring task states, scheduler events, and idle times.
- Integration of a self-written driver for the MP34DT01 microphone.
- Development of peak detection with adjustable threshold value (RMS calculation, filtering).
- Communication and control of peak detection and error transmission via defined MQTT topics.
- Use of WiFi and MQTT (Paho Embedded C) for data transmission of detected peaks and status information.



## Project Structure
- `Core/`: Contains the core include and source files of the RTOS.
- `Drivers/`: Contains the drivers for the STM32L475VGTX.
- `MQTTClient-C/`: Contains a C MQTT client library.
- `MQTTPacket/`: Contains the MQTT protocol library.
- `RTT/`: Containts the Real-Time Transfer (RTT) library used for debugging by SEGGER SystemView.
- `SystemView/`: Contains SEGGER libraries for debugging and system monitoring.
- `WiFi/`: Contains a WiFi driver implementation


## Build Instructions
1. Open the project in STM32CubeIDE.
2. Ensure that the STM32L475VGTX is selected as the target device.
3. Build the project using the IDE's build functionality. You can find screenshots of our IDE configuration in the `docu/` directory.
4. You can also use CLion and CmakeList. For that you need to setuo a DebugSever and a Toolchain in CLion Settings.

## Testing
There are several test szenarios implemented in the `Core/Src/Test` directory. 
You can run these tests to verify the functionality of the RTOS and its components.
You will need Segger SystemView to visualize the test results.

There are also recorded test results in the `docu/` directory, which can be used for reference.
This show system behavior on our side.

### Dynamic Priority Testing
The RTOS now supports changing task priorities at runtime. To test this functionality:

1. Call `init_dynamic_priority_test()` to set up a demonstration of dynamic priority changes
2. Use `task_set_priority(task_ptr, new_priority)` to change a task's priority during execution
3. Monitor the behavior in SystemView to observe how the scheduler adapts to priority changes

**Example usage:**
```c
// Change the priority of the current task to highest priority (0)
task_set_priority(get_current_task(), 0);

// Change a specific task's priority
TCB_sctTCB_t* my_task = &task_list[0];
task_set_priority(my_task, 5);  // Set to medium priority
```

**Note:** Lower priority values indicate higher priority (0 = highest priority).


## Documentation
The documentation for the project is available in the `docu/` directory. It includes:
- System architecture diagrams
- Component descriptions
- Test results and analysis
- Configuration details for the STM32CubeIDE


## MQTT Test Commands
1. send new threshold: $ mosquitto_pub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/set/treshold" -m "1000"
2. send threshold request: $ mosquitto_pub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/get/treshold" -m ""
3. get threshold: $ mosquitto_sub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/treshold" -v
4. get peaks: $ mosquitto_sub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/peakdetected" -v
5. get status: $ mosquitto_sub -h 192.168.189.3 -p 1883 -u "ezse" -P "ezse2025" -t "/ezse/sensor/mp34dt01/status" -v


## Notes
- Ensure in WiFi settings, that devices can communicate with each other if you try to use MQTT over WiFi and have a MQTT broker running on
    the same network.
- Make sure that the MQTT IP address is set


