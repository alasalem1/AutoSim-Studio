#include "vehicle_input_ecu.hpp"

namespace autosim {

VehicleInputECU::VehicleInputECU(EventManager& events)
    : VirtualECU(
        5,
        "Vehicle Input ECU",
        "VEHICLE_INPUT_MODULE",
        events
    ) {
    // Simulated wheel speed inputs.
    setInput("wheel_speed_fl", 0.0);
    setInput("wheel_speed_fr", 0.0);
    setInput("wheel_speed_rl", 0.0);
    setInput("wheel_speed_rr", 0.0);

    // Simulated braking input.
    setInput("brake_pressure", 0.0);

    // Driver powertrain commands.
    setInput("ignition_request", 0.0);
    setInput("accelerator_pedal", 0.0);
    setInput("steering_wheel_input", 0.0);

    // Driver lighting commands.
    setInput("low_beam_request", 0.0);
    setInput("left_indicator_request", 0.0);
    setInput("right_indicator_request", 0.0);
    setInput("hazard_request", 0.0);

    // Initialize corresponding CAN output signals.
    setOutput("wheel_speed_fl", 0.0, 0.0);
    setOutput("wheel_speed_fr", 0.0, 0.0);
    setOutput("wheel_speed_rl", 0.0, 0.0);
    setOutput("wheel_speed_rr", 0.0, 0.0);

    setOutput("brake_pressure", 0.0, 0.0);

    setOutput("ignition_request", 0.0, 0.0);
    setOutput("accelerator_pedal", 0.0, 0.0);
    setOutput("steering_wheel_input", 0.0, 0.0);

    setOutput("low_beam_request", 0.0, 0.0);
    setOutput("left_indicator_request", 0.0, 0.0);
    setOutput("right_indicator_request", 0.0, 0.0);
    setOutput("hazard_request", 0.0, 0.0);
}

void VehicleInputECU::process(double timestamp) {
    if (state() != EcuState::Online) {
        return;
    }

    setOutput("wheel_speed_fl", input("wheel_speed_fl"), timestamp);
    setOutput("wheel_speed_fr", input("wheel_speed_fr"), timestamp);
    setOutput("wheel_speed_rl", input("wheel_speed_rl"), timestamp);
    setOutput("wheel_speed_rr", input("wheel_speed_rr"), timestamp);

    setOutput("brake_pressure", input("brake_pressure"), timestamp);

    setOutput("ignition_request", input("ignition_request"), timestamp);
    setOutput("accelerator_pedal", input("accelerator_pedal"), timestamp);
    setOutput("steering_wheel_input", input("steering_wheel_input"), timestamp);

    setOutput("low_beam_request", input("low_beam_request"), timestamp);
    setOutput("left_indicator_request", input("left_indicator_request"), timestamp);
    setOutput("right_indicator_request", input("right_indicator_request"), timestamp);
    setOutput("hazard_request", input("hazard_request"), timestamp);
}

} // namespace autosim
