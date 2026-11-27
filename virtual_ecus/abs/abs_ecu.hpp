#pragma once

#include "ecu.hpp"

namespace autosim {

class ABSECU : public VirtualECU {
public:
    explicit ABSECU(EventManager& events);

    void process(double timestamp) override;
};

} // namespace autosim
