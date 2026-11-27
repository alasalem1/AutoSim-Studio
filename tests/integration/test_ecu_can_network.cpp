#include "bcm.hpp"
#include "can_bus.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "event_manager.hpp"
#include "rain_sensor.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>
#include <stdexcept>

using namespace autosim;

int main() {
    EventManager events;
    EcuManager manager;
    CanBus bus;

    auto bcm = std::make_unique<BodyControlModule>(1, events);
    auto rain = std::make_unique<RainSensorECU>(events);

    auto* bcm_ptr = bcm.get();
    auto* rain_ptr = rain.get();

    manager.registerEcu(std::move(bcm));
    manager.registerEcu(std::move(rain));

    bcm_ptr->start(0.0);
    rain_ptr->start(0.0);

    EcuCanNetwork network(bus, manager);

    network.registerEcu(1);
    network.registerEcu(3);

    network.addSignalRoute(
        3,
        1,
        0x100,
        "rain_intensity_measured",
        "rain_intensity"
    );

    assert(network.nodeCount() == 2);
    assert(network.routeCount() == 1);
    assert(bus.nodeCount() == 2);

    // Scenario 1: Rain sensor sends light-rain measurement.
    rain_ptr->setInput("rain_intensity", 45.0);
    rain_ptr->process(0.01);

    network.process(0.01);

    assert(std::abs(
        bcm_ptr->input("rain_intensity") - 45.0
    ) < 1e-9);

    bcm_ptr->process(0.01);

    assert(bcm_ptr->output("wiper_level") == 1.0);

    // Scenario 2: Heavy rain is transmitted through CAN.
    rain_ptr->setInput("rain_intensity", 90.0);
    rain_ptr->process(0.02);

    network.process(0.02);
    bcm_ptr->process(0.02);

    assert(std::abs(
        bcm_ptr->input("rain_intensity") - 90.0
    ) < 1e-9);

    assert(bcm_ptr->output("wiper_level") == 3.0);

    // Scenario 3: Faulted source must not transmit new measurements.
    rain_ptr->setFault(0.03);
    rain_ptr->setInput("rain_intensity", 10.0);

    network.process(0.04);

    assert(std::abs(
        bcm_ptr->input("rain_intensity") - 90.0
    ) < 1e-9);

    // Scenario 4: Invalid CAN signal route is rejected.
    bool invalid_route_rejected = false;

    try {
        network.addSignalRoute(
            3,
            1,
            0x100,
            "another_signal",
            "another_input"
        );
    } catch (const std::invalid_argument&) {
        invalid_route_rejected = true;
    }

    assert(invalid_route_rejected);

    // Scenario 5: Invalid simulation timestamp is rejected.
    bool invalid_timestamp_rejected = false;

    try {
        network.process(-1.0);
    } catch (const std::invalid_argument&) {
        invalid_timestamp_rejected = true;
    }

    assert(invalid_timestamp_rejected);

    std::cout << "ECU CAN network integration: PASS\n";
    std::cout << "ECU node registration: PASS\n";
    std::cout << "Rain Sensor -> CAN -> BCM: PASS\n";
    std::cout << "Light rain scenario: PASS\n";
    std::cout << "Heavy rain scenario: PASS\n";
    std::cout << "Faulted ECU transmission protection: PASS\n";
    std::cout << "Invalid route and timestamp validation: PASS\n";

    return 0;
}
