#include "engine_control_module.hpp"

#include <algorithm>

namespace autosim {

EngineControlModule::EngineControlModule(EventManager& events)
    : VirtualECU(
        6,
        "Engine Control Module",
        "ENGINE_CONTROL_MODULE",
        events
    ) {
    setInput("ignition_request", 0.0);
    setInput("accelerator_pedal", 0.0);
    setInput("ambient_temperature_c", 25.0);

    setOutput("engine_running", 0.0, 0.0);
    setOutput("engine_rpm", 0.0, 0.0);
    setOutput("throttle_position", 0.0, 0.0);
    setOutput("engine_temperature_c", engine_temperature_c_, 0.0);
    setOutput("engine_fault", 0.0, 0.0);
}

void EngineControlModule::reset(double timestamp) {
    engine_rpm_ = 0.0;
    engine_temperature_c_ = 25.0;
    engine_fault_ = false;

    setInput("ignition_request", 0.0);
    setInput("accelerator_pedal", 0.0);
    setInput("ambient_temperature_c", 25.0);

    setOutput("engine_running", 0.0, timestamp);
    setOutput("engine_rpm", 0.0, timestamp);
    setOutput("throttle_position", 0.0, timestamp);
    setOutput("engine_temperature_c", engine_temperature_c_, timestamp);
    setOutput("engine_fault", 0.0, timestamp);
}

void EngineControlModule::process(double timestamp) {
    if (state() != EcuState::Online) {
        return;
    }

    const double accelerator = std::clamp(
        input("accelerator_pedal"), 0.0, 100.0
    );

    const double ambient_temperature = std::clamp(
        input("ambient_temperature_c"), -40.0, 60.0
    );

    // Clear the overtemperature fault after sufficient cooling.
    if (engine_fault_ &&
        engine_temperature_c_ <= FAULT_RECOVERY_C) {
        engine_fault_ = false;
    }

    // Trigger overtemperature protection.
    if (engine_temperature_c_ >= OVER_TEMPERATURE_C) {
        engine_fault_ = true;
    }

    const bool ignition_requested =
        input("ignition_request") > 0.5;

    const bool engine_running =
        ignition_requested && !engine_fault_;

    if (engine_running) {
        const double target_rpm =
            IDLE_RPM +
            (accelerator / 100.0) * (MAX_RPM - IDLE_RPM);

        // Smoothly approach the requested engine speed.
        engine_rpm_ += (target_rpm - engine_rpm_) * 0.2;
    } else {
        // Engine speed decays after shutdown or protection.
        engine_rpm_ *= 0.7;

        if (engine_rpm_ < 1.0) {
            engine_rpm_ = 0.0;
        }
    }

    const double throttle_position =
        engine_running ? accelerator : 0.0;

    // Simplified thermal model, updated every 100 ms simulation tick.
    const double heating =
        engine_running
            ? (engine_rpm_ / MAX_RPM) * 0.35
                + (accelerator / 100.0) * 0.20
            : 0.0;

    const double cooling =
        std::max(0.0, engine_temperature_c_ - ambient_temperature)
        * 0.002;

    engine_temperature_c_ += heating - cooling;

    // Apply protection immediately if this tick crosses the limit.
    if (engine_temperature_c_ >= OVER_TEMPERATURE_C) {
        engine_fault_ = true;
    }

    const bool final_engine_running =
        ignition_requested && !engine_fault_;

    setOutput(
        "engine_running",
        final_engine_running ? 1.0 : 0.0,
        timestamp
    );

    setOutput(
        "engine_rpm",
        engine_rpm_,
        timestamp
    );

    setOutput(
        "throttle_position",
        final_engine_running ? throttle_position : 0.0,
        timestamp
    );

    setOutput(
        "engine_temperature_c",
        engine_temperature_c_,
        timestamp
    );

    setOutput(
        "engine_fault",
        engine_fault_ ? 1.0 : 0.0,
        timestamp
    );
}

} // namespace autosim
