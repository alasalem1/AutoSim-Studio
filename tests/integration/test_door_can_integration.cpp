#include "can_bus.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "event_manager.hpp"
#include "door_control_module.hpp"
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
    auto doors = std::make_unique<DoorControlModule>(events);

    auto* vehicle_ptr = vehicle.get();
    auto* doors_ptr = doors.get();

    manager.registerEcu(std::move(vehicle));
    manager.registerEcu(std::move(doors));

    vehicle_ptr->start(0.0);
    doors_ptr->start(0.0);

    EcuCanNetwork network(bus, manager);

    network.registerEcu(5);
    network.registerEcu(8);

    network.addSignalRoute(
        5, 8, 0x240,
        "central_lock_request",
        "central_lock_request"
    );

    network.addSignalRoute(
        5, 8, 0x241,
        "door_fl_lock_request",
        "door_fl_lock_request"
    );

    network.addSignalRoute(
        5, 8, 0x242,
        "door_fr_lock_request",
        "door_fr_lock_request"
    );

    network.addSignalRoute(
        5, 8, 0x243,
        "door_rl_lock_request",
        "door_rl_lock_request"
    );

    network.addSignalRoute(
        5, 8, 0x244,
        "door_rr_lock_request",
        "door_rr_lock_request"
    );

    assert(network.nodeCount() == 2);
    assert(network.routeCount() == 5);

    auto tick = [&](double timestamp) {
        vehicle_ptr->process(timestamp);
        network.process(timestamp);
        doors_ptr->process(timestamp);
    };

    // Scenario 1: Central lock all doors.
    vehicle_ptr->setInput("central_lock_request", 1.0);
    tick(0.1);

    assert(doors_ptr->output("door_fl_locked") == 1.0);
    assert(doors_ptr->output("door_fr_locked") == 1.0);
    assert(doors_ptr->output("door_rl_locked") == 1.0);
    assert(doors_ptr->output("door_rr_locked") == 1.0);
    assert(doors_ptr->output("all_doors_locked") == 1.0);

    // The source ECU consumes the command after publishing it.
    assert(vehicle_ptr->input("central_lock_request") == -1.0);

    // Scenario 2: Individual front-left unlock.
    vehicle_ptr->setInput("door_fl_lock_request", 0.0);
    tick(0.2);

    assert(doors_ptr->output("door_fl_locked") == 0.0);
    assert(doors_ptr->output("door_fr_locked") == 1.0);
    assert(doors_ptr->output("door_rl_locked") == 1.0);
    assert(doors_ptr->output("door_rr_locked") == 1.0);
    assert(doors_ptr->output("all_doors_locked") == 0.0);

    // Scenario 3: Individual rear-right unlock.
    vehicle_ptr->setInput("door_rr_lock_request", 0.0);
    tick(0.3);

    assert(doors_ptr->output("door_fl_locked") == 0.0);
    assert(doors_ptr->output("door_fr_locked") == 1.0);
    assert(doors_ptr->output("door_rl_locked") == 1.0);
    assert(doors_ptr->output("door_rr_locked") == 0.0);

    // Scenario 4: Central unlock.
    vehicle_ptr->setInput("central_lock_request", 0.0);
    tick(0.4);

    assert(doors_ptr->output("door_fl_locked") == 0.0);
    assert(doors_ptr->output("door_fr_locked") == 0.0);
    assert(doors_ptr->output("door_rl_locked") == 0.0);
    assert(doors_ptr->output("door_rr_locked") == 0.0);
    assert(doors_ptr->output("all_doors_locked") == 0.0);

    // Scenario 5: Individual commands for all four doors.
    vehicle_ptr->setInput("door_fl_lock_request", 1.0);
    vehicle_ptr->setInput("door_fr_lock_request", 1.0);
    vehicle_ptr->setInput("door_rl_lock_request", 1.0);
    vehicle_ptr->setInput("door_rr_lock_request", 1.0);
    tick(0.5);

    assert(doors_ptr->output("door_fl_locked") == 1.0);
    assert(doors_ptr->output("door_fr_locked") == 1.0);
    assert(doors_ptr->output("door_rl_locked") == 1.0);
    assert(doors_ptr->output("door_rr_locked") == 1.0);
    assert(doors_ptr->output("all_doors_locked") == 1.0);

    std::cout << "Door CAN integration: PASS\n";
    std::cout << "Vehicle Input ECU -> Door Control Module: PASS\n";
    std::cout << "Central lock/unlock over CAN ID 0x240: PASS\n";
    std::cout << "Individual door commands over CAN IDs 0x241-0x244: PASS\n";
    std::cout << "One-shot command handling: PASS\n";

    return 0;
}
