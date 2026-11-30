#include "engine_control_module.hpp"
#include "event_manager.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

using namespace autosim;

int main() {
    EventManager events;
    EngineControlModule engine(events);

    // Engine starts offline.
    assert(engine.state() == EcuState::Offline);

    engine.start(0.0);

    // Ignition OFF: engine remains stopped.
    engine.process(0.1);
    assert(engine.output("engine_running") == 0.0);
    assert(engine.output("engine_rpm") == 0.0);

    // Start engine at idle.
    engine.setInput("ignition_request", 1.0);
    engine.setInput("accelerator_pedal", 0.0);

    for (int i = 1; i <= 30; ++i) {
        engine.process(i * 0.1);
    }

    assert(engine.output("engine_running") == 1.0);
    assert(engine.output("engine_rpm") > 750.0);
    assert(engine.output("engine_rpm") <= 800.0);
    assert(engine.output("throttle_position") == 0.0);

    // Apply 50% accelerator.
    engine.setInput("accelerator_pedal", 50.0);

    for (int i = 31; i <= 60; ++i) {
        engine.process(i * 0.1);
    }

    assert(engine.output("engine_rpm") > 3000.0);
    assert(engine.output("engine_rpm") < 4000.0);
    assert(engine.output("throttle_position") == 50.0);

    // Accelerator values are clamped to 100%.
    engine.setInput("accelerator_pedal", 150.0);
    engine.process(6.1);
    assert(engine.output("throttle_position") == 100.0);
    assert(engine.output("engine_rpm") <= 6800.0);

    // Ignition OFF: engine stops and throttle closes.
    engine.setInput("ignition_request", 0.0);

    for (int i = 62; i <= 100; ++i) {
        engine.process(i * 0.1);
    }

    assert(engine.output("engine_running") == 0.0);
    assert(engine.output("throttle_position") == 0.0);
    assert(engine.output("engine_rpm") < 1.0);

    // Restart at full accelerator and trigger overtemperature protection.
    engine.setInput("ignition_request", 1.0);
    engine.setInput("accelerator_pedal", 100.0);

    for (int i = 101; i <= 1500; ++i) {
        engine.process(i * 0.1);

        if (engine.output("engine_fault") == 1.0) {
            break;
        }
    }

    assert(engine.output("engine_fault") == 1.0);
    assert(engine.output("engine_running") == 0.0);
    assert(engine.output("throttle_position") == 0.0);
    assert(engine.output("engine_temperature_c") >= 120.0);

    // Switch ignition off and allow the engine to cool.
    engine.setInput("ignition_request", 0.0);
    engine.setInput("accelerator_pedal", 0.0);

    for (int i = 1501; i <= 3000; ++i) {
        engine.process(i * 0.1);

        if (engine.output("engine_fault") == 0.0) {
            break;
        }
    }

    assert(engine.output("engine_fault") == 0.0);
    assert(engine.output("engine_temperature_c") <= 100.0);

    // A faulted VirtualECU must not update its outputs.
    engine.setFault(300.1);
    const double rpm_before_faulted_process =
        engine.output("engine_rpm");

    engine.setInput("ignition_request", 1.0);
    engine.process(300.2);

    assert(engine.output("engine_rpm") == rpm_before_faulted_process);

    std::cout << "Engine Control Module tests: PASS\n";
    return 0;
}
