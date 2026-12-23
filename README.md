# audio_rtos

An embedded audio-monitoring firmware project for the **STM32L475VGTX**. It combines a small preemptive RTOS with microphone acquisition, audio peak detection, and WiFi/MQTT communication.

## Features

- Priority-based preemptive scheduling, tasks, synchronization primitives, delays, and message queues.
- MP34DT01 microphone acquisition through the STM32 DFSDM peripheral.
- Audio filtering and RMS-based peak detection with an adjustable threshold.
- WiFi and MQTT control/data reporting.
- SEGGER RTT and SystemView instrumentation.

## Architecture

The project is organized into layers, with application code composing services provided by lower layers:

- `app/`: Firmware entry point, application task setup, and audio-processing pipeline.
- `kernel/`: RTOS scheduling, task management, IPC, synchronization, and timing primitives.
- `drivers/`: Peripheral-facing audio and WiFi drivers.
- `middleware/`: MQTT client integration and network adaptation.
- `platform/stm32l475/`: STM32 startup, interrupt handlers, HAL support, and platform-specific SystemView configuration.
- `third_party/`: CMSIS, STM32 HAL, SEGGER RTT/SystemView, and MQTT protocol/client libraries.
- `tests/`: RTOS and integration test scenarios, included when `BUILD_TESTS` is enabled.
- `linker/`: STM32L475 flash linker script.

The firmware target is named `firmware`; the CMake project is named `audio_rtos`.

## Requirements

- CMake 3.22 or newer.
- GNU Arm Embedded Toolchain (`arm-none-eabi-gcc`, `arm-none-eabi-objcopy`, and related tools).
- STM32L475VGTX hardware for on-device execution.
- A WiFi access point and MQTT broker for network features.

## Build

Configure and build with the included cross-compilation toolchain file:

```sh
cmake -S . -B build \
  -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi-toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
```

The build creates the firmware ELF, HEX, and BIN outputs in `build/`. Test scenarios are included by default. To build without them:

```sh
cmake -S . -B build-no-tests \
  -DCMAKE_TOOLCHAIN_FILE=cmake/arm-none-eabi-toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTS=OFF
cmake --build build-no-tests --parallel
```

With tests disabled, the firmware starts in normal application mode. For debugging and flashing, configure your IDE/debug server for the STM32L475VGTX; setup references are available under `docu/`.

## MQTT Topics

The firmware uses these topics for threshold control and reporting:

| Topic | Direction | Purpose |
| --- | --- | --- |
| `/ezse/sensor/mp34dt01/set/treshold` | Subscribe | Set the peak-detection threshold |
| `/ezse/sensor/mp34dt01/get/treshold` | Subscribe | Request the current threshold |
| `/ezse/sensor/mp34dt01/treshold` | Publish | Report the current threshold |
| `/ezse/sensor/mp34dt01/peakdetected` | Publish | Report detected audio peaks |
| `/ezse/sensor/mp34dt01/status` | Publish | Report status and errors |

Configure the WiFi network and MQTT broker for your deployment before running the firmware.

## Documentation and License

Project and IDE documentation is available in `docu/`. This project is licensed under the MIT License; see `LICENSE`.
