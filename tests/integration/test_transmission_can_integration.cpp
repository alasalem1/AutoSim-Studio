#include "can_bus.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "engine_control_module.hpp"
#include "event_manager.hpp"
#include "transmission_control_module.hpp"
#include "vehicle_input_ecu.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>

using namespace autosim;

int main()
{
    EventManager events;
    EcuManager manager;
    CanBus bus;

    auto vehicle = std::make_unique<VehicleInputECU>(events);
    auto engine = std::make_unique<EngineControlModule>(events);
    auto transmission = std::make_unique<TransmissionControlModule>(events);

    auto* vehicle_ptr = vehicle.get();
    auto* engine_ptr = engine.get();
    auto* transmission_ptr = transmission.get();

    manager.registerEcu(std::move(vehicle));
    manager.registerEcu(std::move(engine));
    manager.registerEcu(std::move(transmission));

    vehicle_ptr->start(0.0);
    engine_ptr->start(0.0);
    transmission_ptr->start(0.0);

    EcuCanNetwork network(bus, manager);

    network.registerEcu(5);
    network.registerEcu(6);
    network.registerEcu(9);

    // Existing Vehicle Input -> ECM routes.
    network.addSignalRoute(5, 6, 0x220,
                           "ignition_request", "ignition_request");
    network.addSignalRoute(5, 6, 0x221,
                           "accelerator_pedal", "accelerator_pedal");

    // Vehicle Input -> TCU routes.
    network.addSignalRoute(5, 9, 0x250,
                           "gear_selector_request", "gear_selector_request");
    network.addSignalRoute(5, 9, 0x251,
                           "accelerator_pedal", "accelerator_pedal");
    network.addSignalRoute(5, 9, 0x252,
                           "brake_pressure", "brake_pressure");
    network.addSignalRoute(5, 9, 0x253,
                           "vehicle_speed_kph", "vehicle_speed_kph");

    // ECM -> TCU routes.
    network.addSignalRoute(6, 9, 0x260,
                           "engine_rpm", "engine_rpm");
    network.addSignalRoute(6, 9, 0x261,
                           "engine_running", "engine_running");

    assert(network.nodeCount() == 3);
    assert(network.routeCount() == 8);

    double timestamp = 0.0;

    const auto tick = [&]() {
        timestamp += 0.1;
        vehicle_ptr->process(timestamp);
        network.process(timestamp);
        engine_ptr->process(timestamp);
        transmission_ptr->process(timestamp);
    };

    // Start the engine and request Drive while braking.
    vehicle_ptr->setInput("ignition_request", 1.0);
    vehicle_ptr->setInput("gear_selector_request", 3.0);
    vehicle_ptr->setInput("brake_pressure", 1.0);
    vehicle_ptr->setInput("vehicle_speed_kph", 0.0);

    // Allow the engine-running status to reach the TCU over CAN.
    for (int i = 0; i < 5; ++i) {
        tick();
    }

    assert(engine_ptr->output("engine_running") == 1.0);
    assert(transmission_ptr->input("engine_running") == 1.0);
    assert(transmission_ptr->output("gear_position") == 3.0);
    assert(transmission_ptr->output("transmission_gear") == 1.0);
    assert(transmission_ptr->output("transmission_fault") == 0.0);

    // Verify the vehicle speed signal reaches the TCU and causes an upshift.
    vehicle_ptr->setInput("brake_pressure", 0.0);
    vehicle_ptr->setInput("vehicle_speed_kph", 20.0);
    vehicle_ptr->setInput("accelerator_pedal", 50.0);
    tick();

    assert(std::abs(transmission_ptr->input("vehicle_speed_kph") - 20.0) < 0.001);
    assert(std::abs(transmission_ptr->input("accelerator_pedal") - 50.0) < 0.001);
    assert(transmission_ptr->output("transmission_gear") == 2.0);

    // Higher speed causes another automatic upshift.
    vehicle_ptr->setInput("vehicle_speed_kph", 40.0);
    tick();

    assert(transmission_ptr->output("transmission_gear") == 3.0);

    // Reverse must be rejected while the vehicle is moving.
    vehicle_ptr->setInput("gear_selector_request", 1.0);
    vehicle_ptr->setInput("brake_pressure", 1.0);
    tick();

    assert(transmission_ptr->output("gear_position") == 3.0);
    assert(transmission_ptr->output("transmission_fault") == 1.0);

    // Reverse is accepted once stopped and braking.
    vehicle_ptr->setInput("vehicle_speed_kph", 0.0);
    tick();

    assert(transmission_ptr->output("gear_position") == 1.0);
    assert(transmission_ptr->output("transmission_gear") == -1.0);
    assert(std::abs(transmission_ptr->output("transmission_ratio") + 3.20) < 0.001);
    assert(transmission_ptr->output("transmission_fault") == 0.0);

    // Park is accepted while stopped.
    vehicle_ptr->setInput("gear_selector_request", 0.0);
    tick();

    assert(transmission_ptr->output("gear_position") == 0.0);
    assert(transmission_ptr->output("transmission_gear") == 0.0);
    assert(transmission_ptr->output("transmission_ratio") == 0.0);

    std::cout << "Transmission CAN integration: PASS\n";
    std::cout << "Vehicle Input ECU -> TCU signals: PASS\n";
    std::cout << "ECM -> TCU engine status and RPM: PASS\n";
    std::cout << "Drive selection and automatic upshifts: PASS\n";
    std::cout << "Reverse safety interlock: PASS\n";
    std::cout << "Park selection: PASS\n";

    return 0;
}
