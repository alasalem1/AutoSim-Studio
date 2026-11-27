#pragma once

#include "ecu.hpp"

namespace autosim {

class RainSensorECU : public VirtualECU {
public:
    explicit RainSensorECU(EventManager& events);

    void process(double timestamp) override;
};

} // namespace autosim
