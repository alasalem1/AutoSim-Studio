#pragma once

#include "ecu_manager.hpp"

namespace autosim {

class EcuIntegration {
public:
    explicit EcuIntegration(EcuManager& manager);

    void process(double timestamp);

private:
    EcuManager& manager_;

    void transferRainSensorToBCM();
};

} // namespace autosim
