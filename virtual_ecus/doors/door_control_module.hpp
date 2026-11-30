#pragma once

#include "ecu.hpp"

namespace autosim {

class DoorControlModule : public VirtualECU {
public:
    explicit DoorControlModule(EventManager& events);

    void process(double timestamp) override;
    void reset(double timestamp);

private:
    static constexpr double NO_COMMAND = -1.0;
};

} // namespace autosim
