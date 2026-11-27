#pragma once

#include "ecu.hpp"

namespace autosim {

class LightingECU : public VirtualECU {
public:
    explicit LightingECU(EventManager& events);

    void process(double timestamp) override;
};

} // namespace autosim
