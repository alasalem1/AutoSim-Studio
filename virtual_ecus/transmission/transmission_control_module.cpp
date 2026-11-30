#include "transmission_control_module.hpp"

#include <array>
#include <cmath>
#include <cstddef>

namespace autosim {
namespace {

constexpr double PARK = 0.0;
constexpr double REVERSE = 1.0;
constexpr double NEUTRAL = 2.0;
constexpr double DRIVE = 3.0;

constexpr double MAX_SELECTOR = DRIVE;
constexpr double MIN_MOVEMENT_SPEED_KPH = 1.0;
constexpr double BRAKE_INTERLOCK_PERCENT = 1.0;
constexpr double UPSHIFT_RPM = 5200.0;
constexpr double DOWNSHIFT_RPM = 1300.0;

} // namespace

TransmissionControlModule::TransmissionControlModule(EventManager& events)
    : VirtualECU(
        9,
        "Transmission Control Module",
        "TRANSMISSION_CONTROL_MODULE",
        events
    )
{
    setInput("gear_selector_request", PARK);
    setInput("vehicle_speed_kph", 0.0);
    setInput("engine_rpm", 0.0);
    setInput("engine_running", 0.0);
    setInput("accelerator_pedal", 0.0);
    setInput("brake_pressure", 0.0);

    setOutput("gear_position", PARK, 0.0);
    setOutput("transmission_gear", 0.0, 0.0);
    setOutput("transmission_ratio", 0.0, 0.0);
    setOutput("shift_in_progress", 0.0, 0.0);
    setOutput("transmission_fault", 0.0, 0.0);
}

double TransmissionControlModule::ratioForGear(int gear)
{
    switch (gear) {
    case -1: return -3.20;
    case 0:  return 0.0;
    case 1:  return 3.60;
    case 2:  return 2.19;
    case 3:  return 1.41;
    case 4:  return 1.00;
    case 5:  return 0.83;
    case 6:  return 0.69;
    default: return 0.0;
    }
}

int TransmissionControlModule::automaticGear(
    double speedKph,
    double engineRpm,
    int currentGear
)
{
    static constexpr std::array<double, 7> upshiftSpeed = {
        0.0, 18.0, 35.0, 55.0, 80.0, 110.0, 150.0
    };

    static constexpr std::array<double, 7> downshiftSpeed = {
        0.0, 0.0, 12.0, 28.0, 45.0, 68.0, 95.0
    };

    if (currentGear < 1 || currentGear > 6) {
        return 1;
    }

    if (currentGear < 6 &&
        (speedKph >= upshiftSpeed[static_cast<std::size_t>(currentGear)] ||
         engineRpm >= UPSHIFT_RPM)) {
        return currentGear + 1;
    }

    if (currentGear > 1 &&
        (speedKph < downshiftSpeed[static_cast<std::size_t>(currentGear)] ||
         (engineRpm > 0.0 && engineRpm <= DOWNSHIFT_RPM))) {
        return currentGear - 1;
    }

    return currentGear;
}

void TransmissionControlModule::process(double timestamp)
{
    if (state() != EcuState::Online) {
        return;
    }

    double fault = 0.0;
    double shift = 0.0;

    const double requestedSelector = input("gear_selector_request");
    const double speedKph = input("vehicle_speed_kph");
    const double engineRpm = input("engine_rpm");
    const double brakePressure = input("brake_pressure");
    const bool engineRunning = input("engine_running") >= 0.5;

    double selector = output("gear_position");
    int gear = static_cast<int>(output("transmission_gear"));

    const bool selectorIsInteger =
        std::abs(requestedSelector - std::round(requestedSelector)) < 0.001;

    if (!selectorIsInteger ||
        requestedSelector < PARK ||
        requestedSelector > MAX_SELECTOR ||
        speedKph < 0.0 ||
        brakePressure < 0.0) {
        fault = 1.0;
    } else if (requestedSelector != selector) {
        const bool stopped = speedKph <= MIN_MOVEMENT_SPEED_KPH;
        const bool braking = brakePressure >= BRAKE_INTERLOCK_PERCENT;

        const bool requestsParkOrReverse =
            requestedSelector == PARK ||
            requestedSelector == REVERSE;

        const bool requestsMovingGear =
            requestedSelector == REVERSE ||
            requestedSelector == DRIVE;

        bool safe = true;

        if (requestsParkOrReverse && !stopped) {
            safe = false;
        }

        if (requestsMovingGear && !braking) {
            safe = false;
        }

        if (requestsMovingGear && !engineRunning) {
            safe = false;
        }

        if (!safe) {
            fault = 1.0;
        } else {
            selector = requestedSelector;
            shift = 1.0;

            if (selector == REVERSE) {
                gear = -1;
            } else if (selector == DRIVE) {
                gear = 1;
            } else {
                gear = 0;
            }
        }
    }

    if (selector == DRIVE) {
        const int nextGear = automaticGear(speedKph, engineRpm, gear);

        if (nextGear != gear) {
            gear = nextGear;
            shift = 1.0;
        }
    } else if (selector == REVERSE) {
        gear = -1;
    } else {
        gear = 0;
    }

    setOutput("gear_position", selector, timestamp);
    setOutput("transmission_gear", static_cast<double>(gear), timestamp);
    setOutput("transmission_ratio", ratioForGear(gear), timestamp);
    setOutput("shift_in_progress", shift, timestamp);
    setOutput("transmission_fault", fault, timestamp);
}

void TransmissionControlModule::reset(double timestamp)
{
    setInput("gear_selector_request", PARK);
    setInput("vehicle_speed_kph", 0.0);
    setInput("engine_rpm", 0.0);
    setInput("engine_running", 0.0);
    setInput("accelerator_pedal", 0.0);
    setInput("brake_pressure", 0.0);

    setOutput("gear_position", PARK, timestamp);
    setOutput("transmission_gear", 0.0, timestamp);
    setOutput("transmission_ratio", 0.0, timestamp);
    setOutput("shift_in_progress", 0.0, timestamp);
    setOutput("transmission_fault", 0.0, timestamp);
}

} // namespace autosim
