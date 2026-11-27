#include "can_bus.hpp"
#include "can_monitor.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "event_manager.hpp"
#include "lighting_ecu.hpp"
#include "vehicle_input_ecu.hpp"

#include <cassert>
#include <iostream>
#include <memory>

using namespace autosim;

int main() {
    EventManager events;
    EcuManager manager;
    CanBus bus;
    CanMonitor monitor(100);

    auto vehicle = std::make_unique<VehicleInputECU>(events);
    auto lighting = std::make_unique<LightingECU>(events);

    auto* vehicle_ptr = vehicle.get();
    auto* lighting_ptr = lighting.get();

    manager.registerEcu(std::move(vehicle));
    manager.registerEcu(std::move(lighting));

    vehicle_ptr->start(0.0);
    lighting_ptr->start(0.0);

    // Attach the monitor to the ECU CAN network.
    EcuCanNetwork network(bus, manager, &monitor);

    network.registerEcu(5);
    network.registerEcu(2);

    network.addSignalRoute(
        5, 2, 0x210,
        "low_beam_request",
        "low_beam_request"
    );

    assert(monitor.totalTransmitted() == 0);

    // First transmission.
    vehicle_ptr->setInput("low_beam_request", 1.0);
    vehicle_ptr->process(0.01);
    network.process(0.01);

    assert(monitor.totalTransmitted() == 1);
    assert(monitor.identifierCount(0x210) == 1);
    assert(monitor.history().size() == 1);
    assert(monitor.history().back().identifier() == 0x210);
    assert(monitor.history().back().timestamp() == 0.01);
    assert(lighting_ptr->input("low_beam_request") == 1.0);

    // A second network cycle records another transmission.
    vehicle_ptr->process(0.02);
    network.process(0.02);

    assert(monitor.totalTransmitted() == 2);
    assert(monitor.identifierCount(0x210) == 2);
    assert(monitor.history().back().timestamp() == 0.02);

    // A faulted source must not produce another transmission.
    vehicle_ptr->setFault(0.03);
    vehicle_ptr->setInput("low_beam_request", 0.0);
    network.process(0.03);

    assert(monitor.totalTransmitted() == 2);
    assert(monitor.identifierCount(0x210) == 2);
    assert(lighting_ptr->input("low_beam_request") == 1.0);

    std::cout << "CAN monitor integration: PASS\n";
    std::cout << "Monitor attached to ECU CAN network: PASS\n";
    std::cout << "Automatic transmission recording: PASS\n";
    std::cout << "CAN identifier statistics: PASS\n";
    std::cout << "Transmission timestamps: PASS\n";
    std::cout << "Faulted ECU transmission protection: PASS\n";

    return 0;
}
