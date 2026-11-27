#include "rain_sensor.hpp"

namespace autosim {

RainSensorECU::RainSensorECU(EventManager& events)
    : VirtualECU(3,
                 "Rain Sensor ECU",
                 "RAIN_SENSOR_MODULE",
                 events) {
    setInput("rain_intensity", 0.0);

    setOutput("rain_intensity_measured", 0.0, 0.0);
    setOutput("rain_detected", 0.0, 0.0);
}

void RainSensorECU::process(double timestamp) {
    if (state() != EcuState::Online) {
        return;
    }

    const double intensity = input("rain_intensity");

    setOutput("rain_intensity_measured", intensity, timestamp);

    setOutput("rain_detected",
              intensity >= 30.0 ? 1.0 : 0.0,
              timestamp);
}

} // namespace autosim
