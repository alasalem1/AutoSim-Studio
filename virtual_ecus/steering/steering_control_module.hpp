#pragma once

#include "ecu.hpp"

namespace autosim {

class SteeringControlModule : public VirtualECU {
public:
    explicit SteeringControlModule(EventManager& events);

    void process(double timestamp) override;
    void reset(double timestamp);

private:
    static constexpr double MAX_STEERING_ANGLE_DEG = 35.0;
};

} // namespace autosim
