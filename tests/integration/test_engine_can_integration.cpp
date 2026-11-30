#include "can_bus.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "engine_control_module.hpp"
#include "event_manager.hpp"
#include "vehicle_input_ecu.hpp"

#include <cassert>
#include <iostream>
#include <memory>

using namespace autosim;

int main() {
    EventManager events;
    EcuManager manager;
    CanBus bus;

    auto vehicle = std::make_unique<VehicleInputECU>(events);
    auto engine = std::make_unique<EngineControlModule>(events);

    auto* vehicle_ptr = vehicle.get();
    auto* engine_ptr = engine.get();

    manager.registerEcu(std::move(vehicle));
    manager.registerEcu(std::move(engine));

    vehicle_ptr->start(0.0);
    engine_ptr->start(0.0);

    EcuCanNetwork network(bus, manager);

    network.registerEcu(5);
    network.registerEcu(6);

    network.addSignalRoute(
        5, 6, 0x220, "ignition_request", "ignition_request");

    network.addSignalRoute(
        5, 6, 0x221, "accelerator_pedal", "accelerator_pedal");

    assert(network.nodeCount() == 2);
    assert(network.routeCount() == 2);

    // Scenario 1: Ignition OFF.
    vehicle_ptr->setInput("ignition_request", 0.0);
    vehicle_ptr->setInput("accelerator_pedal", 0.0);

    vehicle_ptr->process(0.1);
    network.process(0.1);
    engine_ptr->process(0.1);

    assert(engine_ptr->input("ignition_request") == 0.0);
    assert(engine_ptr->output("engine_running") == 0.0);

    // Scenario 2: Ignition ON at idle.
    vehicle_ptr->setInput("ignition_request", 1.0);
    vehicle_ptr->setInput("accelerator_pedal", 0.0);

    for (int i = 1; i <= 30; ++i) {
        const double timestamp = i * 0.1;
        vehicle_ptr->process(timestamp);
        network.process(timestamp);
        engine_ptr->process(timestamp);
    }

    assert(engine_ptr->input("ignition_request") == 1.0);
    assert(engine_ptr->output("engine_running") == 1.0);
    assert(engine_ptr->output("engine_rpm") > 750.0);
    assert(engine_ptr->output("engine_rpm") <= 800.0);

    // Scenario 3: Accelerator command transmitted over CAN.
    vehicle_ptr->setInput("accelerator_pedal", 50.0);

    for (int i = 31; i <= 60; ++i) {
        const double timestamp = i * 0.1;
        vehicle_ptr->process(timestamp);
        network.process(timestamp);
        engine_ptr->process(timestamp);
    }

    assert(engine_ptr->input("accelerator_pedal") == 50.0);
    assert(engine_ptr->output("throttle_position") == 50.0);
    assert(engine_ptr->output("engine_rpm") > 3000.0);
    assert(engine_ptr->output("engine_rpm") < 4000.0);

    // Scenario 4: Ignition OFF stops the engine.
    vehicle_ptr->setInput("ignition_request", 0.0);
    vehicle_ptr->setInput("accelerator_pedal", 0.0);

    for (int i = 61; i <= 110; ++i) {
        const double timestamp = i * 0.1;
        vehicle_ptr->process(timestamp);
        network.process(timestamp);
        engine_ptr->process(timestamp);
    }

    assert(engine_ptr->input("ignition_request") == 0.0);
    assert(engine_ptr->input("accelerator_pedal") == 0.0);
    assert(engine_ptr->output("engine_running") == 0.0);
    assert(engine_ptr->output("engine_rpm") < 1.0);

    std::cout << "Engine CAN integration: PASS\n";
    std::cout << "Vehicle Input ECU -> Engine Control Module: PASS\n";
    std::cout << "Ignition command over CAN ID 0x220: PASS\n";
    std::cout << "Accelerator command over CAN ID 0x221: PASS\n";
    std::cout << "Engine idle and acceleration response: PASS\n";
    std::cout << "Engine shutdown command: PASS\n";

    return 0;
}
