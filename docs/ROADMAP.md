# AutoSim Studio Roadmap

Status key: done = implemented and run, next = planned for the coming weeks,
later = good ideas, not scheduled.

## Done
- Simulation engine, scheduler and event manager
- Virtual CAN bus, CAN monitor and ECU CAN network
- Virtual ECUs: Lighting, Vehicle Input, BCM, ABS, Rain Sensor (14 automated tests)
- Qt dashboard with simulation controls and lighting requests
- 3D X-ray vehicle with ECU modules, colored CAN harness, click-to-inspect ECU
  cards, and lamps that follow the control panel
- Continuous integration for the core library and tests

## Next
- Register BCM, ABS and Rain Sensor in the dashboard with real IDs
- Show the last CAN frame (ID and data) on each ECU card
- Camera reset button in the 3D view
- Fault injection (for example ABS stops transmitting) with a diagnostic
  trouble code shown in the dashboard
- Simple vehicle model: speed, braking and steering feeding the ECUs

## Later
- SocketCAN / `vcan` support
- UDS diagnostic services
- LIN simulation
- Signal database (DBC-style) for named CAN signals
- Performance and reliability testing
- Build the Qt dashboard in CI
