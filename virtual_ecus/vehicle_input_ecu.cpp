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

    // Transmission selector and manually simulated vehicle speed.
    setInput("gear_selector_request", 0.0);
    setInput("vehicle_speed_kph", 0.0);

    // Driver lighting commands.
    setInput("low_beam_request", 0.0);
    setInput("left_indicator_request", 0.0);
    setInput("right_indicator_request", 0.0);
    setInput("hazard_request", 0.0);

    // One-shot door locking commands. -1 means no command.
    setInput("central_lock_request", -1.0);
    setInput("door_fl_lock_request", -1.0);
    setInput("door_fr_lock_request", -1.0);
    setInput("door_rl_lock_request", -1.0);
    setInput("door_rr_lock_request", -1.0);

    // Initialize corresponding CAN output signals.
    setOutput("wheel_speed_fl", 0.0, 0.0);
    setOutput("wheel_speed_fr", 0.0, 0.0);
    setOutput("wheel_speed_rl", 0.0, 0.0);
    setOutput("wheel_speed_rr", 0.0, 0.0);

    setOutput("brake_pressure", 0.0, 0.0);

    setOutput("ignition_request", 0.0, 0.0);
    setOutput("accelerator_pedal", 0.0, 0.0);
    setOutput("steering_wheel_input", 0.0, 0.0);

    setOutput("gear_selector_request", 0.0, 0.0);
    setOutput("vehicle_speed_kph", 0.0, 0.0);

    setOutput("low_beam_request", 0.0, 0.0);
    setOutput("left_indicator_request", 0.0, 0.0);
    setOutput("right_indicator_request", 0.0, 0.0);
    setOutput("hazard_request", 0.0, 0.0);

    setOutput("central_lock_request", -1.0, 0.0);
    setOutput("door_fl_lock_request", -1.0, 0.0);
    setOutput("door_fr_lock_request", -1.0, 0.0);
    setOutput("door_rl_lock_request", -1.0, 0.0);
    setOutput("door_rr_lock_request", -1.0, 0.0);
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

    setOutput("gear_selector_request", input("gear_selector_request"), timestamp);
    setOutput("vehicle_speed_kph", input("vehicle_speed_kph"), timestamp);

    setOutput("low_beam_request", input("low_beam_request"), timestamp);
    setOutput("left_indicator_request", input("left_indicator_request"), timestamp);
    setOutput("right_indicator_request", input("right_indicator_request"), timestamp);
    setOutput("hazard_request", input("hazard_request"), timestamp);

    // Publish door commands once, then consume them.
    const char* door_commands[] = {
        "central_lock_request",
        "door_fl_lock_request",
        "door_fr_lock_request",
        "door_rl_lock_request",
        "door_rr_lock_request"
    };

    for (const char* command : door_commands) {
        setOutput(command, input(command), timestamp);
        setInput(command, -1.0);
    }
}

} // namespace autosim
