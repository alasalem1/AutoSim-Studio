#include "bcm.hpp"

namespace autosim {

BodyControlModule::BodyControlModule(
    std::uint32_t id,
    EventManager& events
)
    : VirtualECU(
        id,
        "BCM",
        "BODY_CONTROL_MODULE",
        events
    )
{
    setInput("ambient_light_lux", 1000.0);
    setInput("rain_intensity", 0.0);
}

void BodyControlModule::process(double timestamp)
{
    if (state() != EcuState::Online) {
        return;
    }

    const double ambient_light = input("ambient_light_lux");
    const double rain = input("rain_intensity");

    // Automatic headlights
    const double headlights =
        ambient_light <= LIGHT_THRESHOLD_LUX ? 1.0 : 0.0;

    setOutput("headlights_on", headlights, timestamp);

    // Automatic windshield wipers
    double wiper_level = 0.0;

    if (rain >= RAIN_HIGH_THRESHOLD) {
        wiper_level = 3.0;
    } else if (rain >= RAIN_MEDIUM_THRESHOLD) {
        wiper_level = 2.0;
    } else if (rain >= RAIN_LOW_THRESHOLD) {
        wiper_level = 1.0;
    }

    setOutput("wiper_level", wiper_level, timestamp);
}

} // namespace autosim
