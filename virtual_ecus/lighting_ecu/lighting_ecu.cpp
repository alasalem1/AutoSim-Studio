#include "lighting_ecu.hpp"

namespace autosim {

LightingECU::LightingECU(EventManager& events)
    : VirtualECU(2,
                 "Lighting Control ECU",
                 "LIGHTING_CONTROL_MODULE",
                 events) {
    setInput("low_beam_request", 0.0);
    setInput("left_indicator_request", 0.0);
    setInput("right_indicator_request", 0.0);
    setInput("hazard_request", 0.0);

    setOutput("low_beam_active", 0.0, 0.0);
    setOutput("left_indicator_active", 0.0, 0.0);
    setOutput("right_indicator_active", 0.0, 0.0);
}

void LightingECU::process(double timestamp) {
    if (state() != EcuState::Online) {
        return;
    }

    const bool hazard = input("hazard_request") > 0.5;
    const bool left = input("left_indicator_request") > 0.5;
    const bool right = input("right_indicator_request") > 0.5;

    setOutput("low_beam_active",
              input("low_beam_request") > 0.5 ? 1.0 : 0.0,
              timestamp);

    setOutput("left_indicator_active",
              (hazard || left) ? 1.0 : 0.0,
              timestamp);

    setOutput("right_indicator_active",
              (hazard || right) ? 1.0 : 0.0,
              timestamp);
}

} // namespace autosim
