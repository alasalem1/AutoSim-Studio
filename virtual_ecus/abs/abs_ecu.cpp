#include "abs_ecu.hpp"

#include <algorithm>

namespace autosim {

ABSECU::ABSECU(EventManager& events)
    : VirtualECU(4,
                 "Anti-lock Braking ECU",
                 "ABS_CONTROL_MODULE",
                 events) {

    setInput("wheel_speed_fl", 0.0);
    setInput("wheel_speed_fr", 0.0);
    setInput("wheel_speed_rl", 0.0);
    setInput("wheel_speed_rr", 0.0);
    setInput("brake_pressure", 0.0);

    setOutput("wheel_lock_detected", 0.0, 0.0);
    setOutput("abs_active", 0.0, 0.0);
    setOutput("brake_pressure_command", 0.0, 0.0);
}

void ABSECU::process(double timestamp) {
    if (state() != EcuState::Online) {
        return;
    }

    const double fl = input("wheel_speed_fl");
    const double fr = input("wheel_speed_fr");
    const double rl = input("wheel_speed_rl");
    const double rr = input("wheel_speed_rr");

    const double brakePressure = input("brake_pressure");

    const double averageSpeed = (fl + fr + rl + rr) / 4.0;

    const double minimumSpeed = std::min(
        std::min(fl, fr),
        std::min(rl, rr)
    );

    // Simplified wheel-lock detection:
    // A wheel is potentially locked when its speed is
    // significantly below the average wheel speed.
    const bool wheelLocked =
        averageSpeed > 5.0 &&
        minimumSpeed < averageSpeed * 0.5;

    const bool absActive = wheelLocked && brakePressure > 0.0;

    setOutput("wheel_lock_detected",
              wheelLocked ? 1.0 : 0.0,
              timestamp);

    setOutput("abs_active",
              absActive ? 1.0 : 0.0,
              timestamp);

    setOutput("brake_pressure_command",
              absActive ? brakePressure * 0.7 : brakePressure,
              timestamp);
}

} // namespace autosim
