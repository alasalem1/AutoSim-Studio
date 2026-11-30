#pragma once

#include "ecu.hpp"

namespace autosim {

class TransmissionControlModule : public VirtualECU {
public:
    explicit TransmissionControlModule(EventManager& events);

    void process(double timestamp) override;
    void reset(double timestamp);

private:
    static double ratioForGear(int gear);
    static int automaticGear(double speedKph, double engineRpm, int currentGear);
};

} // namespace autosim
