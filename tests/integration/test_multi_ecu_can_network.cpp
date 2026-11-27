#include "abs_ecu.hpp"
#include "can_bus.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "event_manager.hpp"
#include "lighting_ecu.hpp"
#include "vehicle_input_ecu.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>

using namespace autosim;

int main() {
    EventManager events;
    EcuManager manager;
    CanBus bus;

    auto vehicle = std::make_unique<VehicleInputECU>(events);
    auto abs = std::make_unique<ABSECU>(events);
    auto lighting = std::make_unique<LightingECU>(events);

    auto* vehicle_ptr = vehicle.get();
    auto* abs_ptr = abs.get();
    auto* lighting_ptr = lighting.get();

    manager.registerEcu(std::move(vehicle));
    manager.registerEcu(std::move(abs));
    manager.registerEcu(std::move(lighting));

    vehicle_ptr->start(0.0);
    abs_ptr->start(0.0);
    lighting_ptr->start(0.0);

    EcuCanNetwork network(bus, manager);

    network.registerEcu(5);
    network.registerEcu(4);
    network.registerEcu(2);

    // Vehicle Input ECU -> ABS ECU.
    network.addSignalRoute(5, 4, 0x200, "wheel_speed_fl", "wheel_speed_fl");
    network.addSignalRoute(5, 4, 0x201, "wheel_speed_fr", "wheel_speed_fr");
    network.addSignalRoute(5, 4, 0x202, "wheel_speed_rl", "wheel_speed_rl");
    network.addSignalRoute(5, 4, 0x203, "wheel_speed_rr", "wheel_speed_rr");
    network.addSignalRoute(5, 4, 0x204, "brake_pressure", "brake_pressure");

    // Vehicle Input ECU -> Lighting ECU.
    network.addSignalRoute(5, 2, 0x210, "low_beam_request", "low_beam_request");
    network.addSignalRoute(5, 2, 0x211, "left_indicator_request", "left_indicator_request");
    network.addSignalRoute(5, 2, 0x212, "right_indicator_request", "right_indicator_request");
    network.addSignalRoute(5, 2, 0x213, "hazard_request", "hazard_request");

    assert(network.nodeCount() == 3);
    assert(network.routeCount() == 9);

    // Scenario 1: Normal driving and braking.
    vehicle_ptr->setInput("wheel_speed_fl", 80.0);
    vehicle_ptr->setInput("wheel_speed_fr", 80.0);
    vehicle_ptr->setInput("wheel_speed_rl", 80.0);
    vehicle_ptr->setInput("wheel_speed_rr", 80.0);
    vehicle_ptr->setInput("brake_pressure", 100.0);

    vehicle_ptr->process(0.01);
    network.process(0.01);
    abs_ptr->process(0.01);

    assert(abs_ptr->output("wheel_lock_detected") == 0.0);
    assert(abs_ptr->output("abs_active") == 0.0);
    assert(std::abs(abs_ptr->output("brake_pressure_command") - 100.0) < 1e-9);

    // Scenario 2: One wheel slows significantly.
    vehicle_ptr->setInput("wheel_speed_rr", 10.0);

    vehicle_ptr->process(0.02);
    network.process(0.02);
    abs_ptr->process(0.02);

    assert(abs_ptr->output("wheel_lock_detected") == 1.0);
    assert(abs_ptr->output("abs_active") == 1.0);
    assert(std::abs(abs_ptr->output("brake_pressure_command") - 70.0) < 1e-9);

    // Scenario 3: Driver requests headlights and left indicator.
    vehicle_ptr->setInput("low_beam_request", 1.0);
    vehicle_ptr->setInput("left_indicator_request", 1.0);
    vehicle_ptr->setInput("right_indicator_request", 0.0);
    vehicle_ptr->setInput("hazard_request", 0.0);

    vehicle_ptr->process(0.03);
    network.process(0.03);
    lighting_ptr->process(0.03);

    assert(lighting_ptr->output("low_beam_active") == 1.0);
    assert(lighting_ptr->output("left_indicator_active") == 1.0);
    assert(lighting_ptr->output("right_indicator_active") == 0.0);

    // Scenario 4: Hazard request activates both indicators.
    vehicle_ptr->setInput("left_indicator_request", 0.0);
    vehicle_ptr->setInput("hazard_request", 1.0);

    vehicle_ptr->process(0.04);
    network.process(0.04);
    lighting_ptr->process(0.04);

    assert(lighting_ptr->output("left_indicator_active") == 1.0);
    assert(lighting_ptr->output("right_indicator_active") == 1.0);

    // Scenario 5: Faulted source does not transmit new values.
    vehicle_ptr->setFault(0.05);
    vehicle_ptr->setInput("low_beam_request", 0.0);
    vehicle_ptr->setInput("wheel_speed_rr", 80.0);

    network.process(0.06);

    // The receiving ECUs retain their last received values.
    assert(abs_ptr->input("wheel_speed_rr") == 10.0);
    assert(lighting_ptr->input("low_beam_request") == 1.0);

    std::cout << "Multi-ECU CAN integration: PASS\n";
    std::cout << "Vehicle Input ECU registration: PASS\n";
    std::cout << "Five vehicle signals -> ABS over CAN: PASS\n";
    std::cout << "Normal braking scenario: PASS\n";
    std::cout << "Simulated wheel-lock detection: PASS\n";
    std::cout << "ABS brake-pressure reduction: PASS\n";
    std::cout << "Four driver commands -> Lighting over CAN: PASS\n";
    std::cout << "Headlight and indicator control: PASS\n";
    std::cout << "Hazard light operation: PASS\n";
    std::cout << "Faulted source transmission protection: PASS\n";

    return 0;
}
