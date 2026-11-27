#pragma once

#include "ecu.hpp"

namespace autosim {

class BodyControlModule : public VirtualECU {
public:
    explicit BodyControlModule(
        std::uint32_t id,
        EventManager& events
    );

    void process(double timestamp) override;

private:
    static constexpr double LIGHT_THRESHOLD_LUX = 100.0;
    static constexpr double RAIN_LOW_THRESHOLD = 30.0;
    static constexpr double RAIN_MEDIUM_THRESHOLD = 60.0;
    static constexpr double RAIN_HIGH_THRESHOLD = 85.0;
};

} // namespace autosim
