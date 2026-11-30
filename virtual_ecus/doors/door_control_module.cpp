#include "door_control_module.hpp"

namespace autosim {

DoorControlModule::DoorControlModule(EventManager& events)
    : VirtualECU(
        8,
        "Door Control Module",
        "DOOR_CONTROL_MODULE",
        events
    ) {
    // -1 means no new command.
    setInput("central_lock_request", NO_COMMAND);

    setInput("door_fl_lock_request", NO_COMMAND);
    setInput("door_fr_lock_request", NO_COMMAND);
    setInput("door_rl_lock_request", NO_COMMAND);
    setInput("door_rr_lock_request", NO_COMMAND);

    // All doors start unlocked.
    setOutput("door_fl_locked", 0.0, 0.0);
    setOutput("door_fr_locked", 0.0, 0.0);
    setOutput("door_rl_locked", 0.0, 0.0);
    setOutput("door_rr_locked", 0.0, 0.0);
    setOutput("all_doors_locked", 0.0, 0.0);
}

void DoorControlModule::reset(double timestamp) {
    setInput("central_lock_request", NO_COMMAND);

    setInput("door_fl_lock_request", NO_COMMAND);
    setInput("door_fr_lock_request", NO_COMMAND);
    setInput("door_rl_lock_request", NO_COMMAND);
    setInput("door_rr_lock_request", NO_COMMAND);

    setOutput("door_fl_locked", 0.0, timestamp);
    setOutput("door_fr_locked", 0.0, timestamp);
    setOutput("door_rl_locked", 0.0, timestamp);
    setOutput("door_rr_locked", 0.0, timestamp);
    setOutput("all_doors_locked", 0.0, timestamp);
}

void DoorControlModule::process(double timestamp) {
    if (state() != EcuState::Online) {
        return;
    }

    // A central command changes all four door lock states.
    const double central_command = input("central_lock_request");

    if (central_command == 0.0 || central_command == 1.0) {
        setOutput("door_fl_locked", central_command, timestamp);
        setOutput("door_fr_locked", central_command, timestamp);
        setOutput("door_rl_locked", central_command, timestamp);
        setOutput("door_rr_locked", central_command, timestamp);
    }

    // Individual commands override the central command for that door.
    const char* request_names[] = {
        "door_fl_lock_request",
        "door_fr_lock_request",
        "door_rl_lock_request",
        "door_rr_lock_request"
    };

    const char* output_names[] = {
        "door_fl_locked",
        "door_fr_locked",
        "door_rl_locked",
        "door_rr_locked"
    };

    for (int i = 0; i < 4; ++i) {
        const double command = input(request_names[i]);

        if (command == 0.0 || command == 1.0) {
            setOutput(output_names[i], command, timestamp);
        }

        // Consume the one-shot command.
        setInput(request_names[i], NO_COMMAND);
    }

    setInput("central_lock_request", NO_COMMAND);

    const bool all_locked =
        output("door_fl_locked") == 1.0 &&
        output("door_fr_locked") == 1.0 &&
        output("door_rl_locked") == 1.0 &&
        output("door_rr_locked") == 1.0;

    setOutput(
        "all_doors_locked",
        all_locked ? 1.0 : 0.0,
        timestamp
    );
}

} // namespace autosim
