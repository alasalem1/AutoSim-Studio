#include "steering_control_module.hpp"
#include "event_manager.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

using namespace autosim;

int main() {
    EventManager events;
    SteeringControlModule steering(events);

    // ECU starts offline.
    assert(steering.id() == 7);
    assert(steering.state() == EcuState::Offline);

    steering.start(0.0);

    // Center position.
    steering.process(0.1);
    assert(steering.output("steering_angle_deg") == 0.0);

    // Full steering to the left.
    steering.setInput("steering_wheel_input", -100.0);
    steering.process(0.2);

    assert(std::abs(
        steering.output("steering_angle_deg") + 35.0
    ) < 0.001);

    // Full steering to the right.
    steering.setInput("steering_wheel_input", 100.0);
    steering.process(0.3);

    assert(std::abs(
        steering.output("steering_angle_deg") - 35.0
    ) < 0.001);

    // Half steering to the right.
    steering.setInput("steering_wheel_input", 50.0);
    steering.process(0.4);

    assert(std::abs(
        steering.output("steering_angle_deg") - 17.5
    ) < 0.001);

    // Half steering to the left.
    steering.setInput("steering_wheel_input", -50.0);
    steering.process(0.5);

    assert(std::abs(
        steering.output("steering_angle_deg") + 17.5
    ) < 0.001);

    // Clamp invalid positive input.
    steering.setInput("steering_wheel_input", 150.0);
    steering.process(0.6);

    assert(std::abs(
        steering.output("steering_angle_deg") - 35.0
    ) < 0.001);

    // Clamp invalid negative input.
    steering.setInput("steering_wheel_input", -150.0);
    steering.process(0.7);

    assert(std::abs(
        steering.output("steering_angle_deg") + 35.0
    ) < 0.001);

    // Reset returns the steering wheel to center.
    steering.reset(0.8);

    assert(steering.input("steering_wheel_input") == 0.0);
    assert(steering.output("steering_angle_deg") == 0.0);

    // A faulted ECU must not update its output.
    steering.setInput("steering_wheel_input", 100.0);
    steering.process(0.9);

    const double previous_angle =
        steering.output("steering_angle_deg");

    steering.setFault(1.0);
    steering.setInput("steering_wheel_input", -100.0);
    steering.process(1.1);

    assert(
        steering.output("steering_angle_deg") == previous_angle
    );

    std::cout << "Steering Control Module tests: PASS\n";

    return 0;
}
