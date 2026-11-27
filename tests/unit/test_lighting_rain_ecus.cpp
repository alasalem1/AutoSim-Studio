#include "event_manager.hpp"
#include "lighting_ecu.hpp"
#include "rain_sensor.hpp"

#include <cassert>
#include <iostream>

using namespace autosim;

int main() {
    EventManager events;

    LightingECU lighting(events);
    RainSensorECU rain(events);

    lighting.start(0.0);
    rain.start(0.0);

    // Test low-beam headlights.
    lighting.setInput("low_beam_request", 1.0);
    lighting.process(0.01);

    assert(lighting.output("low_beam_active") == 1.0);

    // Test left indicator.
    lighting.setInput("left_indicator_request", 1.0);
    lighting.process(0.02);

    assert(lighting.output("left_indicator_active") == 1.0);
    assert(lighting.output("right_indicator_active") == 0.0);

    // Test hazard lights.
    lighting.setInput("hazard_request", 1.0);
    lighting.process(0.03);

    assert(lighting.output("left_indicator_active") == 1.0);
    assert(lighting.output("right_indicator_active") == 1.0);

    // Test rain detection below threshold.
    rain.setInput("rain_intensity", 20.0);
    rain.process(0.04);

    assert(rain.output("rain_intensity_measured") == 20.0);
    assert(rain.output("rain_detected") == 0.0);

    // Test rain detection above threshold.
    rain.setInput("rain_intensity", 65.0);
    rain.process(0.05);

    assert(rain.output("rain_intensity_measured") == 65.0);
    assert(rain.output("rain_detected") == 1.0);

    // Faulted ECUs must not process new inputs.
    rain.setFault(0.06);
    rain.setInput("rain_intensity", 90.0);
    rain.process(0.07);

    assert(rain.output("rain_intensity_measured") == 65.0);

    std::cout << "Lighting ECU tests: PASS\n";
    std::cout << "Rain Sensor ECU tests: PASS\n";

    return 0;
}
