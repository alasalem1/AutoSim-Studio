#include "transmission_control_module.hpp"
#include "event_manager.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

using namespace autosim;

namespace {
constexpr double PARK = 0.0;
constexpr double REVERSE = 1.0;
constexpr double NEUTRAL = 2.0;
constexpr double DRIVE = 3.0;
}

int main()
{
    EventManager events;
    TransmissionControlModule tcu(events);

    assert(tcu.id() == 9);
    assert(tcu.state() == EcuState::Offline);
    assert(tcu.output("gear_position") == PARK);
    assert(tcu.output("transmission_gear") == 0.0);

    // Offline ECU ignores requests.
    tcu.setInput("gear_selector_request", DRIVE);
    tcu.process(0.1);
    assert(tcu.output("gear_position") == PARK);

    tcu.start(0.2);

    // Drive requires the brake and a running engine.
    tcu.setInput("engine_running", 1.0);
    tcu.setInput("brake_pressure", 0.0);
    tcu.process(0.3);
    assert(tcu.output("gear_position") == PARK);
    assert(tcu.output("transmission_fault") == 1.0);

    // Valid Drive selection.
    tcu.setInput("brake_pressure", 1.0);
    tcu.process(0.4);
    assert(tcu.output("gear_position") == DRIVE);
    assert(tcu.output("transmission_gear") == 1.0);
    assert(std::abs(tcu.output("transmission_ratio") - 3.60) < 0.001);
    assert(tcu.output("shift_in_progress") == 1.0);
    assert(tcu.output("transmission_fault") == 0.0);

    // Automatic upshifts using manual vehicle speed.
    tcu.setInput("vehicle_speed_kph", 20.0);
    tcu.setInput("engine_rpm", 2500.0);
    tcu.process(0.5);
    assert(tcu.output("transmission_gear") == 2.0);
    assert(std::abs(tcu.output("transmission_ratio") - 2.19) < 0.001);

    tcu.setInput("vehicle_speed_kph", 40.0);
    tcu.process(0.6);
    assert(tcu.output("transmission_gear") == 3.0);

    tcu.setInput("vehicle_speed_kph", 60.0);
    tcu.process(0.7);
    assert(tcu.output("transmission_gear") == 4.0);

    tcu.setInput("vehicle_speed_kph", 90.0);
    tcu.process(0.8);
    assert(tcu.output("transmission_gear") == 5.0);

    tcu.setInput("vehicle_speed_kph", 120.0);
    tcu.process(0.9);
    assert(tcu.output("transmission_gear") == 6.0);
    assert(std::abs(tcu.output("transmission_ratio") - 0.69) < 0.001);

    // Automatic downshifts.
    tcu.setInput("vehicle_speed_kph", 60.0);
    tcu.setInput("engine_rpm", 2000.0);
    tcu.process(1.0);
    assert(tcu.output("transmission_gear") == 5.0);

    tcu.setInput("vehicle_speed_kph", 40.0);
    tcu.process(1.1);
    assert(tcu.output("transmission_gear") == 4.0);

    // Reverse requires the vehicle to be stopped, braking, and engine running.
    tcu.setInput("gear_selector_request", REVERSE);
    tcu.setInput("vehicle_speed_kph", 0.0);
    tcu.setInput("brake_pressure", 1.0);
    tcu.process(1.2);
    assert(tcu.output("gear_position") == REVERSE);
    assert(tcu.output("transmission_gear") == -1.0);
    assert(std::abs(tcu.output("transmission_ratio") + 3.20) < 0.001);

    // Reverse to Neutral.
    tcu.setInput("gear_selector_request", NEUTRAL);
    tcu.process(1.3);
    assert(tcu.output("gear_position") == NEUTRAL);
    assert(tcu.output("transmission_gear") == 0.0);
    assert(tcu.output("transmission_ratio") == 0.0);

    // Neutral to Drive.
    tcu.setInput("gear_selector_request", DRIVE);
    tcu.process(1.4);
    assert(tcu.output("gear_position") == DRIVE);

    // Park is rejected while moving.
    tcu.setInput("vehicle_speed_kph", 10.0);
    tcu.setInput("gear_selector_request", PARK);
    tcu.process(1.5);
    assert(tcu.output("gear_position") == DRIVE);
    assert(tcu.output("transmission_fault") == 1.0);

    // Invalid selector and negative speed are rejected.
    tcu.setInput("vehicle_speed_kph", 0.0);
    tcu.setInput("gear_selector_request", 7.0);
    tcu.process(1.6);
    assert(tcu.output("gear_position") == DRIVE);
    assert(tcu.output("transmission_fault") == 1.0);

    tcu.setInput("gear_selector_request", DRIVE);
    tcu.setInput("vehicle_speed_kph", -5.0);
    tcu.process(1.7);
    assert(tcu.output("transmission_fault") == 1.0);

    // Engine stopped prevents selection of Drive from Neutral.
    tcu.setInput("vehicle_speed_kph", 0.0);
    tcu.setInput("gear_selector_request", NEUTRAL);
    tcu.process(1.8);
    assert(tcu.output("gear_position") == NEUTRAL);

    tcu.setInput("gear_selector_request", DRIVE);
    tcu.setInput("engine_running", 0.0);
    tcu.process(1.9);
    assert(tcu.output("gear_position") == NEUTRAL);
    assert(tcu.output("transmission_fault") == 1.0);

    // Reset returns the TCU to Park.
    tcu.reset(2.0);
    assert(tcu.input("gear_selector_request") == PARK);
    assert(tcu.input("vehicle_speed_kph") == 0.0);
    assert(tcu.output("gear_position") == PARK);
    assert(tcu.output("transmission_gear") == 0.0);
    assert(tcu.output("transmission_ratio") == 0.0);
    assert(tcu.output("shift_in_progress") == 0.0);
    assert(tcu.output("transmission_fault") == 0.0);

    // Faulted ECU does not process requests.
    tcu.setFault(2.1);
    tcu.setInput("gear_selector_request", DRIVE);
    tcu.setInput("engine_running", 1.0);
    tcu.setInput("brake_pressure", 1.0);
    tcu.process(2.2);
    assert(tcu.output("gear_position") == PARK);

    std::cout << "Transmission Control Module tests: PASS\n";
    std::cout << "Selector interlocks and gear ratios: PASS\n";
    std::cout << "Automatic upshift and downshift: PASS\n";
    std::cout << "Invalid requests and fault handling: PASS\n";

    return 0;
}
