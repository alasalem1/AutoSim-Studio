#include "ecu_integration.hpp"

#include <stdexcept>

namespace autosim {

EcuIntegration::EcuIntegration(EcuManager& manager)
    : manager_(manager) {
}

void EcuIntegration::transferRainSensorToBCM() {
    auto* rainSensor = manager_.find(3);
    auto* bcm = manager_.find(1);

    if (rainSensor == nullptr || bcm == nullptr) {
        return;
    }

    if (rainSensor->state() != EcuState::Online ||
        bcm->state() != EcuState::Online) {
        return;
    }

    bcm->setInput(
        "rain_intensity",
        rainSensor->output("rain_intensity_measured")
    );
}

void EcuIntegration::process(double timestamp) {
    // Validate simulation time before modifying ECU states.
    if (timestamp < 0.0) {
        throw std::invalid_argument(
            "Integration timestamp cannot be negative"
        );
    }

    // 1. Process the rain sensor first.
    if (auto* rainSensor = manager_.find(3)) {
        if (rainSensor->state() == EcuState::Online) {
            rainSensor->process(timestamp);
        }
    }

    // 2. Transfer its measurement to the BCM.
    transferRainSensorToBCM();

    // 3. Process all remaining ECUs in deterministic ID order.
    for (std::uint32_t id : {1u, 2u, 4u}) {
        auto* ecu = manager_.find(id);

        if (ecu != nullptr && ecu->state() == EcuState::Online) {
            ecu->process(timestamp);
        }
    }
}

} // namespace autosim
