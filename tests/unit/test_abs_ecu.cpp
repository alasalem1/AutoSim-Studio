#include "abs_ecu.hpp"
#include "event_manager.hpp"

#include <cassert>
#include <iostream>

using namespace autosim;

int main() {
    EventManager events;
    ABSECU abs(events);

    abs.start(0.0);

    // Normal driving: all wheels have similar speed.
    abs.setInput("wheel_speed_fl", 80.0);
    abs.setInput("wheel_speed_fr", 82.0);
    abs.setInput("wheel_speed_rl", 79.0);
    abs.setInput("wheel_speed_rr", 81.0);
    abs.setInput("brake_pressure", 50.0);

    abs.process(0.01);

    assert(abs.output("wheel_lock_detected") == 0.0);
    assert(abs.output("abs_active") == 0.0);
    assert(abs.output("brake_pressure_command") == 50.0);

    // Simulated wheel-lock condition.
    abs.setInput("wheel_speed_fl", 5.0);
    abs.setInput("wheel_speed_fr", 80.0);
    abs.setInput("wheel_speed_rl", 78.0);
    abs.setInput("wheel_speed_rr", 82.0);
    abs.setInput("brake_pressure", 60.0);

    abs.process(0.02);

    assert(abs.output("wheel_lock_detected") == 1.0);
    assert(abs.output("abs_active") == 1.0);
    assert(abs.output("brake_pressure_command") == 42.0);

    // No braking pressure: no ABS intervention.
    abs.setInput("brake_pressure", 0.0);
    abs.process(0.03);

    assert(abs.output("wheel_lock_detected") == 1.0);
    assert(abs.output("abs_active") == 0.0);

    // Faulted ECU must not process new values.
    abs.setFault(0.04);
    abs.setInput("wheel_speed_fl", 80.0);
    abs.process(0.05);

    assert(abs.output("wheel_lock_detected") == 1.0);

    std::cout << "ABS ECU tests: PASS\n";

    return 0;
}
