#include "steering_control_module.hpp"

#include <algorithm>

namespace autosim {

SteeringControlModule::SteeringControlModule(EventManager& events)
    : VirtualECU(
        7,
        "Steering Control Module",
        "STEERING_CONTROL_MODULE",
        events
    ) {
    setInput("steering_wheel_input", 0.0);

    setOutput("steering_angle_deg", 0.0, 0.0);
}

void SteeringControlModule::reset(double timestamp) {
    setInput("steering_wheel_input", 0.0);

    setOutput("steering_angle_deg", 0.0, timestamp);
}

void SteeringControlModule::process(double timestamp) {
    if (state() != EcuState::Online) {
        return;
    }

    const double steering_input = std::clamp(
        input("steering_wheel_input"),
        -100.0,
        100.0
    );

    const double steering_angle =
        (steering_input / 100.0) * MAX_STEERING_ANGLE_DEG;

    setOutput(
        "steering_angle_deg",
        steering_angle,
        timestamp
    );
}

} // namespace autosim
