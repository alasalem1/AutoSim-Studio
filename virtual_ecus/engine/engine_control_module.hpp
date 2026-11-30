#pragma once

#include "ecu.hpp"

namespace autosim {

class EngineControlModule : public VirtualECU {
public:
    explicit EngineControlModule(EventManager& events);

    void process(double timestamp) override;
    void reset(double timestamp);

private:
    double engine_rpm_ = 0.0;
    double engine_temperature_c_ = 25.0;
    bool engine_fault_ = false;

    static constexpr double IDLE_RPM = 800.0;
    static constexpr double MAX_RPM = 6800.0;
    static constexpr double OVER_TEMPERATURE_C = 120.0;
    static constexpr double FAULT_RECOVERY_C = 100.0;
};

} // namespace autosim
