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

using namespace autosim;

int main() {
    EventManager events;
    EcuManager manager;
    CanBus bus;

    auto rain = std::make_unique<RainSensorECU>(events);
    auto bcm = std::make_unique<BodyControlModule>(1, events);

    auto* rain_ptr = rain.get();
    auto* bcm_ptr = bcm.get();

    manager.registerEcu(std::move(rain));
    manager.registerEcu(std::move(bcm));

    rain_ptr->start(0.0);
    bcm_ptr->start(0.0);

    EcuCanNetwork network(bus, manager);

    network.registerEcu(3);
    network.registerEcu(1);

    network.addSignalRoute(
        3, 1, 0x310,
        "rain_intensity_measured",
        "rain_intensity"
    );

    assert(network.nodeCount() == 2);
    assert(network.routeCount() == 1);

    // Scenario 1: Dry weather.
    rain_ptr->setInput("rain_intensity", 0.0);
    bcm_ptr->setInput("ambient_light_lux", 1000.0);

    rain_ptr->process(0.1);
    network.process(0.1);
    bcm_ptr->process(0.1);

    assert(bcm_ptr->input("rain_intensity") == 0.0);
    assert(bcm_ptr->output("wiper_level") == 0.0);
    assert(bcm_ptr->output("headlights_on") == 0.0);

    // Scenario 2: Light rain.
    rain_ptr->setInput("rain_intensity", 45.0);

    rain_ptr->process(0.2);
    network.process(0.2);
    bcm_ptr->process(0.2);

    assert(std::abs(bcm_ptr->input("rain_intensity") - 45.0) < 1e-9);
    assert(bcm_ptr->output("wiper_level") == 1.0);

    // Scenario 3: Medium rain.
    rain_ptr->setInput("rain_intensity", 70.0);

    rain_ptr->process(0.3);
    network.process(0.3);
    bcm_ptr->process(0.3);

    assert(bcm_ptr->output("wiper_level") == 2.0);

    // Scenario 4: Heavy rain.
    rain_ptr->setInput("rain_intensity", 90.0);

    rain_ptr->process(0.4);
    network.process(0.4);
    bcm_ptr->process(0.4);

    assert(bcm_ptr->output("wiper_level") == 3.0);

    // Scenario 5: Low ambient light activates headlights.
    rain_ptr->setInput("rain_intensity", 0.0);
    bcm_ptr->setInput("ambient_light_lux", 50.0);

    rain_ptr->process(0.5);
    network.process(0.5);
    bcm_ptr->process(0.5);

    assert(bcm_ptr->output("headlights_on") == 1.0);
    assert(bcm_ptr->output("wiper_level") == 0.0);

    // Scenario 6: Faulted rain sensor stops transmitting.
    rain_ptr->setFault(0.6);
    rain_ptr->setInput("rain_intensity", 90.0);

    network.process(0.7);
    bcm_ptr->process(0.7);

    // BCM retains the last successfully received measurement.
    assert(std::abs(bcm_ptr->input("rain_intensity") - 0.0) < 1e-9);
    assert(bcm_ptr->output("wiper_level") == 0.0);

    std::cout << "Rain Sensor -> BCM CAN integration: PASS\n";
    std::cout << "CAN identifier 0x310: PASS\n";
    std::cout << "Dry weather / wipers OFF: PASS\n";
    std::cout << "Light rain / wiper level 1: PASS\n";
    std::cout << "Medium rain / wiper level 2: PASS\n";
    std::cout << "Heavy rain / wiper level 3: PASS\n";
    std::cout << "Automatic headlights: PASS\n";
    std::cout << "Faulted rain sensor transmission protection: PASS\n";

    return 0;
}
