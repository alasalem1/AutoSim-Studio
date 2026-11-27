#pragma once

#include "ecu.hpp"

namespace autosim {

class VehicleInputECU : public VirtualECU {
public:
    explicit VehicleInputECU(EventManager& events);

    void process(double timestamp) override;
};

} // namespace autosim
