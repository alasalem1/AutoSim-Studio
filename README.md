# AutoSim Studio



**A real-time virtual automotive engineering platform for ECU development, CAN communication, and interactive vehicle systems simulation.**

AutoSim Studio is a modular automotive simulation environment built with **C++17, Qt 6, QML, and Qt Quick 3D**. It models a network of electronic control units (ECUs), simulates communication over a virtual CAN network, and visualizes vehicle behavior through an interactive 3D cockpit.

The platform brings together embedded software concepts, automotive network architecture, control-module logic, and 3D visualization in one software-based environment — without requiring physical vehicle hardware.

## Project highlights

- **Modular virtual ECU architecture** with independent control modules and signal-based interactions.
- **Virtual CAN communication** with frame handling, message routing, and network monitoring.
- **Interactive 3D vehicle cockpit** with independently animated wheels and steering response.
- **Powertrain simulation** covering engine operation, throttle input, gear selection, and automatic transmission behavior.
- **Vehicle systems simulation** including braking and ABS, steering, lighting, body control, and rain sensing.
- **Qt-based engineering dashboard** for operating and monitoring the simulated vehicle.
- **Automated validation** through unit and integration tests.

## Core capabilities

### 1. Virtual electronic control units

The architecture separates vehicle functions into dedicated software ECUs, including:

| ECU / Module                      | Responsibility                                      |
| --------------------------------- | --------------------------------------------------- |
| Engine Control Module (ECM)       | Ignition, engine state, RPM, and throttle response  |
| Transmission Control Module (TCM) | Gear selection, shift logic, and transmission state |
| Anti-lock Braking System (ABS)    | Brake pressure and wheel-lock simulation            |
| Steering Control Module           | Steering input and steering-angle state             |
| Body Control Module (BCM)         | Vehicle body and comfort-related functions          |
| Lighting Control Module           | Headlights, indicators, and exterior lighting       |
| Vehicle Input ECU                 | Driver controls, pedals, and selector requests      |
| Rain Sensor ECU                   | Rain detection and sensor-driven behavior           |

Each module maintains its own inputs, outputs, and processing logic. Inter-module communication is handled through the virtual network rather than relying on direct UI-to-ECU coupling.

### 2. CAN network simulation

AutoSim Studio includes a software-based CAN communication layer designed around automotive network concepts:

- CAN frame representation and validation.
- Standard 11-bit CAN identifier handling.
- Virtual CAN bus with registered communication nodes.
- ECU-to-ECU signal routing.
- Frame encoding and decoding.
- Receive queues and acceptance filtering.
- CAN network monitoring and integration tests.

This provides a foundation for experimenting with distributed ECU behavior and message-based vehicle architectures.

### 3. Interactive 3D vehicle environment

The Qt Quick 3D cockpit connects the simulation state to a 3D vehicle model.

Implemented visualization features include:

- Real-time 3D vehicle presentation.
- Independently addressable front and rear wheel nodes.
- Speed-dependent wheel rotation.
- Forward and reverse wheel rotation direction.
- Front-wheel steering response.
- Interactive camera orbit and zoom.
- Visual vehicle lighting and turn-signal behavior.
- ECU visualization and network-related scene elements.

The wheel animation is driven by vehicle speed and transmission state, rather than by a purely decorative animation loop.

### 4. Powertrain and vehicle systems

The dashboard exposes controls and state information for the simulated vehicle, including:

- Engine ignition and running state.
- Engine RPM and throttle position.
- Accelerator and brake inputs.
- Park, Reverse, Neutral, and Drive selection.
- Automatic transmission gear and ratio.
- Vehicle speed.
- Steering angle and status.
- Brake pressure and ABS wheel-lock simulation.

The simulation controller coordinates ECU processing and CAN message exchange during each simulation cycle.

## Software architecture

```text
                    AUTOSIM STUDIO
                           |
              +------------+------------+
              |                         |
       Qt 6 / QML Dashboard       Simulation Core
              |                  C++17
              |                         |
       Dashboard Controller      Scheduler / Events
              |                         |
              +------------+------------+
                           |
                    ECU Architecture
                           |
       +-------------------+-------------------+
       |                   |                   |
   Powertrain          Chassis             Body Systems
   ECM / TCM           ABS / Steering      BCM / Lighting
       |                   |                   |
       +-------------------+-------------------+
                           |
                    Virtual CAN Network
                           |
                 CAN Bus / Signal Routing
                           |
                  ECU Communication
                           |
                 Vehicle State Feedback
                           |
                   Qt Quick 3D View
```

## Technology stack

| Area                    | Technology                        |
| ----------------------- | --------------------------------- |
| Programming language    | C++17                             |
| Build system            | CMake                             |
| Build generator         | Ninja                             |
| UI framework            | Qt 6                              |
| UI language             | QML                               |
| 3D visualization        | Qt Quick 3D                       |
| Vehicle model           | glTF / GLB                        |
| Communication           | Virtual CAN bus                   |
| Testing                 | CTest, unit and integration tests |
| Development environment | Ubuntu 22.04 / WSL2               |

## Repository structure

```text
AutoSim-Studio/
├── core/
│   ├── simulation engine
│   ├── scheduler
│   └── event management
├── communication/
│   └── can/
│       ├── CAN frames
│       ├── virtual CAN bus
│       ├── ECU CAN network
│       └── CAN monitoring
├── virtual_ecus/
│   ├── engine/
│   ├── transmission/
│   ├── abs/
│   ├── steering/
│   ├── lighting/
│   ├── bcm/
│   ├── rain_sensor/
│   └── vehicle_input/
├── visualization/
│   └── dashboard/
│       └── qt/
│           ├── Main.qml
│           ├── Vehicle3D.qml
│           └── dashboard controller
├── assets/
│   └── vehicles/
├── tools/
├── tests/
├── CMakeLists.txt
└── README.md
```

## Build and run

### Requirements

- Ubuntu 22.04 or compatible Linux environment.
- C++17 compiler.
- CMake and Ninja.
- Qt 6 development packages.
- Qt Quick and Qt Quick 3D modules.

### Configure and build

```bash
cmake -S . -B build -G Ninja
cmake --build build -j2
```

### Run the application

```bash
QT_QPA_PLATFORM=xcb ./build/autosim-gui
```

### Run automated tests

```bash
ctest --test-dir build --output-on-failure
```

## Operating the simulation

1. Launch AutoSim Studio and start the simulation.
2. Enable engine ignition.
3. Use the vehicle input controls to operate the accelerator, brake, and gear selector.
4. Select Park, Reverse, Neutral, or Drive.
5. Observe engine and transmission state changes in the dashboard.
6. Adjust vehicle speed and steering input to observe the 3D vehicle response.
7. Explore braking and ABS behavior, lighting, and other ECU functions.
8. Orbit and zoom the 3D camera to inspect the vehicle environment.

## Engineering objectives

AutoSim Studio is designed as an extensible foundation for exploring:

- Distributed automotive ECU architectures.
- CAN-based communication and signal routing.
- Embedded control-module software design.
- Powertrain and chassis system interactions.
- Automotive simulation and visualization.
- Software-based integration testing.

## Roadmap

Potential future extensions include:

- UDS diagnostics and diagnostic trouble codes.
- Fault injection and ECU failure scenarios.
- SocketCAN and Linux `vcan` integration.
- Expanded vehicle dynamics and sensor models.
- Configurable CAN databases and signal definitions.
- Additional ECU modules and integration scenarios.

## Validation scope

AutoSim Studio is a software simulation and engineering development project. Its behavior is validated through software tests and simulated scenarios. It is not a certified automotive system, and no physical vehicle, production ECU, or road-safety validation is claimed.

## Author

**Ala Salem**

Embedded Systems | Automotive Software | C++ | Qt/QML | Embedded Linux

GitHub: [@alasalem1](https://github.com/alasalem1)

---

*AutoSim Studio — Explore, simulate, and visualize automotive electronic systems in software.*
