#include "can_bus.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "event_manager.hpp"
#include "steering_control_module.hpp"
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
    auto steering = std::make_unique<SteeringControlModule>(events);

    auto* vehicle_ptr = vehicle.get();
    auto* steering_ptr = steering.get();

    manager.registerEcu(std::move(vehicle));
    manager.registerEcu(std::move(steering));

    vehicle_ptr->start(0.0);
    steering_ptr->start(0.0);

    EcuCanNetwork network(bus, manager);

    network.registerEcu(5);
    network.registerEcu(7);

    network.addSignalRoute(
        5, 7, 0x230,
        "steering_wheel_input",
        "steering_wheel_input"
    );

    assert(network.nodeCount() == 2);
    assert(network.routeCount() == 1);

    // Full left steering.
    vehicle_ptr->setInput("steering_wheel_input", -100.0);
    vehicle_ptr->process(0.1);
    network.process(0.1);
    steering_ptr->process(0.1);

    assert(steering_ptr->input("steering_wheel_input") == -100.0);
    assert(std::abs(
        steering_ptr->output("steering_angle_deg") + 35.0
    ) < 0.001);

    // Half right steering.
    vehicle_ptr->setInput("steering_wheel_input", 50.0);
    vehicle_ptr->process(0.2);
    network.process(0.2);
    steering_ptr->process(0.2);

    assert(steering_ptr->input("steering_wheel_input") == 50.0);
    assert(std::abs(
        steering_ptr->output("steering_angle_deg") - 17.5
    ) < 0.001);

    // Center steering.
    vehicle_ptr->setInput("steering_wheel_input", 0.0);
    vehicle_ptr->process(0.3);
    network.process(0.3);
    steering_ptr->process(0.3);

    assert(steering_ptr->input("steering_wheel_input") == 0.0);
    assert(steering_ptr->output("steering_angle_deg") == 0.0);

    // Full right steering.
    vehicle_ptr->setInput("steering_wheel_input", 100.0);
    vehicle_ptr->process(0.4);
    network.process(0.4);
    steering_ptr->process(0.4);

    assert(std::abs(
        steering_ptr->output("steering_angle_deg") - 35.0
    ) < 0.001);

    // Out-of-range input is clamped by the steering ECU.
    vehicle_ptr->setInput("steering_wheel_input", 150.0);
    vehicle_ptr->process(0.5);
    network.process(0.5);
    steering_ptr->process(0.5);

    assert(steering_ptr->input("steering_wheel_input") == 150.0);
    assert(std::abs(
        steering_ptr->output("steering_angle_deg") - 35.0
    ) < 0.001);

    std::cout << "Steering CAN integration: PASS\n";
    std::cout << "Vehicle Input ECU -> Steering Control Module: PASS\n";
    std::cout << "Steering command over CAN ID 0x230: PASS\n";
    std::cout << "Left, center and right steering: PASS\n";
    std::cout << "Steering angle calculation over CAN: PASS\n";

    return 0;
}
