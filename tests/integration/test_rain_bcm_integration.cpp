#include "bcm.hpp"
#include "ecu_integration.hpp"
#include "ecu_manager.hpp"
#include "rain_sensor.hpp"

#include <cassert>
#include <cmath>
#include <iostream>
#include <memory>

using namespace autosim;

int main() {
    EventManager events;
    EcuManager manager;

    auto bcm = std::make_unique<BodyControlModule>(1, events);
    auto rain = std::make_unique<RainSensorECU>(events);

    auto* bcmPtr = bcm.get();
    auto* rainPtr = rain.get();

    manager.registerEcu(std::move(bcm));
    manager.registerEcu(std::move(rain));

    bcmPtr->start(0.0);
    rainPtr->start(0.0);

    EcuIntegration integration(manager);

    // Scenario 1: Light rain.
    rainPtr->setInput("rain_intensity", 45.0);
    integration.process(0.01);

    assert(rainPtr->output("rain_intensity_measured") == 45.0);
    assert(bcmPtr->input("rain_intensity") == 45.0);
    assert(bcmPtr->output("wiper_level") == 1.0);

    // Scenario 2: Heavy rain.
    rainPtr->setInput("rain_intensity", 90.0);
    integration.process(0.02);

    assert(rainPtr->output("rain_detected") == 1.0);
    assert(bcmPtr->input("rain_intensity") == 90.0);
    assert(bcmPtr->output("wiper_level") == 3.0);

    // Scenario 3: Rain stops.
    rainPtr->setInput("rain_intensity", 0.0);
    integration.process(0.03);

    assert(bcmPtr->output("wiper_level") == 0.0);

    // Scenario 4: Faulted rain sensor must not update BCM.
    rainPtr->setFault(0.04);
    rainPtr->setInput("rain_intensity", 60.0);

    integration.process(0.05);

    assert(bcmPtr->input("rain_intensity") == 0.0);
    assert(bcmPtr->output("wiper_level") == 0.0);

    // Scenario 5: Automatic headlights still work.
    bcmPtr->setInput("ambient_light_lux", 50.0);
    integration.process(0.06);

    assert(bcmPtr->output("headlights_on") == 1.0);

    std::cout << "Rain Sensor -> BCM integration: PASS\n";
    std::cout << "Light rain scenario: PASS\n";
    std::cout << "Heavy rain scenario: PASS\n";
    std::cout << "Rain stopped scenario: PASS\n";
    std::cout << "Sensor fault scenario: PASS\n";
    std::cout << "Automatic headlights scenario: PASS\n";

    return 0;
}
