#include "dashboard_controller.hpp"

#include <QVariantMap>

#include <algorithm>

#include <iomanip>
#include <sstream>

namespace autosim {

DashboardController::DashboardController(QObject* parent)
    : QObject(parent) {
    configureSimulation();

    connect(
        &timer_,
        &QTimer::timeout,
        this,
        &DashboardController::advanceSimulation
    );

    // The simulation starts when the user presses START.
    updateDashboard();
}

bool DashboardController::simulationRunning() const {
    return timer_.isActive();
}

bool DashboardController::simulationPaused() const {
    return paused_;
}

QString DashboardController::simulationStatus() const {
    if (timer_.isActive()) {
        return "RUNNING";
    }

    if (paused_) {
        return "PAUSED";
    }

    return "STOPPED";
}

void DashboardController::startSimulation() {
    if (timer_.isActive()) {
        return;
    }

    paused_ = false;
    timer_.start(100);
    emit dashboardUpdated();
}

void DashboardController::pauseSimulation() {
    if (!timer_.isActive()) {
        return;
    }

    timer_.stop();
    paused_ = true;
    emit dashboardUpdated();
}

void DashboardController::resumeSimulation() {
    if (paused_) {
        startSimulation();
    }
}

void DashboardController::resetSimulation() {
    timer_.stop();
    paused_ = false;

    simulation_time_ = 0.0;
    tick_count_ = 0;

    // Clear all recorded CAN transmissions and statistics.
    monitor_.clear();

    // Restore the initial driver lighting requests.
    low_beam_requested_ = true;
    left_indicator_requested_ = false;
    right_indicator_requested_ = false;
    hazard_lights_requested_ = false;

    vehicle_->setInput("low_beam_request", 1.0);
    vehicle_->setInput("left_indicator_request", 0.0);
    vehicle_->setInput("right_indicator_request", 0.0);
    vehicle_->setInput("hazard_request", 0.0);

    rain_intensity_ = 0.0;
    ambient_light_lux_ = 1000.0;

    rain_sensor_->setInput("rain_intensity", rain_intensity_);
    bcm_->setInput("ambient_light_lux", ambient_light_lux_);
    bcm_->setInput("rain_intensity", rain_intensity_);

    brake_pressure_ = 0.0;
    wheel_lock_simulation_ = false;
    engine_ignition_requested_ = false;
    accelerator_pedal_ = 0.0;
    vehicle_->setInput("wheel_speed_fl", 80.0);
    vehicle_->setInput("wheel_speed_fr", 80.0);
    vehicle_->setInput("wheel_speed_rl", 80.0);
    vehicle_->setInput("wheel_speed_rr", 80.0);
    vehicle_->setInput("brake_pressure", brake_pressure_);
    vehicle_->setInput("ignition_request", 0.0);
    vehicle_->setInput("accelerator_pedal", 0.0);
    engine_->reset(simulation_time_);
    steering_wheel_input_ = 0.0;
    vehicle_->setInput("steering_wheel_input", 0.0);
    steering_->reset(simulation_time_);
    doors_->reset(simulation_time_);

    gear_selector_request_ = 0;
    vehicle_speed_kph_ = 0.0;
    vehicle_->setInput("gear_selector_request", 0.0);
    vehicle_->setInput("vehicle_speed_kph", 0.0);
    transmission_->reset(simulation_time_);

    vehicle_->setInput("central_lock_request", -1.0);
    vehicle_->setInput("door_fl_lock_request", -1.0);
    vehicle_->setInput("door_fr_lock_request", -1.0);
    vehicle_->setInput("door_rl_lock_request", -1.0);
    vehicle_->setInput("door_rr_lock_request", -1.0);

    updateDashboard();
}

void DashboardController::configureSimulation() {
    auto vehicle = std::make_unique<VehicleInputECU>(events_);
    vehicle_ = vehicle.get();

    auto lighting = std::make_unique<LightingECU>(events_);
    lighting_ = lighting.get();

    auto rain_sensor = std::make_unique<RainSensorECU>(events_);
    rain_sensor_ = rain_sensor.get();

    auto bcm = std::make_unique<BodyControlModule>(1, events_);
    bcm_ = bcm.get();

    auto abs = std::make_unique<ABSECU>(events_);
    abs_ = abs.get();

    auto engine = std::make_unique<EngineControlModule>(events_);
    engine_ = engine.get();

    auto steering = std::make_unique<SteeringControlModule>(events_);
    steering_ = steering.get();

    auto doors = std::make_unique<DoorControlModule>(events_);
    doors_ = doors.get();

    auto transmission = std::make_unique<TransmissionControlModule>(events_);
    transmission_ = transmission.get();

    manager_.registerEcu(std::move(vehicle));
    manager_.registerEcu(std::move(lighting));
    manager_.registerEcu(std::move(rain_sensor));
    manager_.registerEcu(std::move(bcm));
    manager_.registerEcu(std::move(abs));
    manager_.registerEcu(std::move(engine));
    manager_.registerEcu(std::move(steering));
    manager_.registerEcu(std::move(doors));
    manager_.registerEcu(std::move(transmission));

    vehicle_->start(0.0);
    lighting_->start(0.0);
    rain_sensor_->start(0.0);
    bcm_->start(0.0);
    abs_->start(0.0);
    engine_->start(0.0);
    steering_->start(0.0);
    doors_->start(0.0);
    transmission_->start(0.0);

    network_ = std::make_unique<EcuCanNetwork>(
        bus_,
        manager_,
        &monitor_
    );

    network_->registerEcu(5);
    network_->registerEcu(2);
    network_->registerEcu(3);
    network_->registerEcu(1);
    network_->registerEcu(4);
    network_->registerEcu(6);
    network_->registerEcu(7);
    network_->registerEcu(8);
    network_->registerEcu(9);

    // Vehicle Input ECU -> ABS ECU over CAN.
    network_->addSignalRoute(5, 4, 0x200, "wheel_speed_fl", "wheel_speed_fl");
    network_->addSignalRoute(5, 4, 0x201, "wheel_speed_fr", "wheel_speed_fr");
    network_->addSignalRoute(5, 4, 0x202, "wheel_speed_rl", "wheel_speed_rl");
    network_->addSignalRoute(5, 4, 0x203, "wheel_speed_rr", "wheel_speed_rr");
    network_->addSignalRoute(5, 4, 0x204, "brake_pressure", "brake_pressure");

    // Vehicle Input ECU -> Engine Control Module over CAN.
    network_->addSignalRoute(
        5, 6, 0x220,
        "ignition_request",
        "ignition_request"
    );
    network_->addSignalRoute(
        5, 6, 0x221,
        "accelerator_pedal",
        "accelerator_pedal"
    );

    // Vehicle Input ECU -> Steering Control Module over CAN.
    network_->addSignalRoute(
        5, 7, 0x230,
        "steering_wheel_input",
        "steering_wheel_input"
    );

    // Vehicle Input ECU -> Door Control Module over CAN.
    network_->addSignalRoute(
        5, 8, 0x240,
        "central_lock_request",
        "central_lock_request"
    );
    network_->addSignalRoute(
        5, 8, 0x241,
        "door_fl_lock_request",
        "door_fl_lock_request"
    );
    network_->addSignalRoute(
        5, 8, 0x242,
        "door_fr_lock_request",
        "door_fr_lock_request"
    );
    network_->addSignalRoute(
        5, 8, 0x243,
        "door_rl_lock_request",
        "door_rl_lock_request"
    );
    network_->addSignalRoute(
        5, 8, 0x244,
        "door_rr_lock_request",
        "door_rr_lock_request"
    );

    // Vehicle Input ECU -> Transmission Control Module over CAN.
    network_->addSignalRoute(5, 9, 0x250,
                             "gear_selector_request", "gear_selector_request");
    network_->addSignalRoute(5, 9, 0x251,
                             "accelerator_pedal", "accelerator_pedal");
    network_->addSignalRoute(5, 9, 0x252,
                             "brake_pressure", "brake_pressure");
    network_->addSignalRoute(5, 9, 0x253,
                             "vehicle_speed_kph", "vehicle_speed_kph");

    // Engine Control Module -> Transmission Control Module over CAN.
    network_->addSignalRoute(6, 9, 0x260, "engine_rpm", "engine_rpm");
    network_->addSignalRoute(6, 9, 0x261, "engine_running", "engine_running");

    network_->addSignalRoute(
        5, 2, 0x210,
        "low_beam_request",
        "low_beam_request"
    );

    network_->addSignalRoute(
        5, 2, 0x211,
        "left_indicator_request",
        "left_indicator_request"
    );

    network_->addSignalRoute(
        5, 2, 0x212,
        "right_indicator_request",
        "right_indicator_request"
    );

    network_->addSignalRoute(
        5, 2, 0x213,
        "hazard_request",
        "hazard_request"
    );

    // Rain Sensor ECU -> BCM over CAN.
    network_->addSignalRoute(
        3, 1, 0x310,
        "rain_intensity_measured",
        "rain_intensity"
    );

    vehicle_->setInput("low_beam_request", 1.0);
    vehicle_->setInput("left_indicator_request", 0.0);
    vehicle_->setInput("right_indicator_request", 0.0);
    vehicle_->setInput("hazard_request", 0.0);

    vehicle_->setInput("wheel_speed_fl", 80.0);
    vehicle_->setInput("wheel_speed_fr", 80.0);
    vehicle_->setInput("wheel_speed_rl", 80.0);
    vehicle_->setInput("wheel_speed_rr", 80.0);
    vehicle_->setInput("brake_pressure", brake_pressure_);
    vehicle_->setInput("ignition_request", 0.0);
    vehicle_->setInput("accelerator_pedal", 0.0);
    vehicle_->setInput("steering_wheel_input", 0.0);
    vehicle_->setInput("gear_selector_request", 0.0);
    vehicle_->setInput("vehicle_speed_kph", 0.0);

    engine_->setInput("ambient_temperature_c", 25.0);

    rain_sensor_->setInput("rain_intensity", rain_intensity_);
    bcm_->setInput("ambient_light_lux", ambient_light_lux_);
}

void DashboardController::advanceSimulation() {
    simulation_time_ += 0.1;
    ++tick_count_;

    // A 1 Hz flash cycle: 500 ms ON, followed by 500 ms OFF.
    const bool blink_on = ((tick_count_ - 1) % 10) < 5;

    // Hazard mode takes priority over individual indicators.
    const bool hazard_active = hazard_lights_requested_ && blink_on;
    const bool left_active =
        !hazard_lights_requested_ && left_indicator_requested_ && blink_on;
    const bool right_active =
        !hazard_lights_requested_ && right_indicator_requested_ && blink_on;

    vehicle_->setInput(
        "low_beam_request",
        low_beam_requested_ ? 1.0 : 0.0
    );
    vehicle_->setInput(
        "left_indicator_request",
        left_active ? 1.0 : 0.0
    );
    vehicle_->setInput(
        "right_indicator_request",
        right_active ? 1.0 : 0.0
    );
    vehicle_->setInput(
        "hazard_request",
        hazard_active ? 1.0 : 0.0
    );

    // Process the source ECU, transmit CAN frames, then process
    // the receiving Lighting ECU.
    // Generate simulated wheel-speed and braking signals.
    vehicle_->setInput("wheel_speed_fl", 80.0);
    vehicle_->setInput("wheel_speed_fr", 80.0);
    vehicle_->setInput("wheel_speed_rl", 80.0);
    vehicle_->setInput("wheel_speed_rr",
                       wheel_lock_simulation_ ? 10.0 : 80.0);
    vehicle_->setInput("brake_pressure", brake_pressure_);
    vehicle_->setInput(
        "ignition_request",
        engine_ignition_requested_ ? 1.0 : 0.0
    );
    vehicle_->setInput("accelerator_pedal", accelerator_pedal_);
    vehicle_->setInput("steering_wheel_input", steering_wheel_input_);
    vehicle_->setInput("gear_selector_request",
                       static_cast<double>(gear_selector_request_));
    vehicle_->setInput("vehicle_speed_kph", vehicle_speed_kph_);

    // Process source ECUs before CAN transmission.
    vehicle_->process(simulation_time_);
    rain_sensor_->process(simulation_time_);

    // Transfer all ECU signals through the virtual CAN network.
    network_->process(simulation_time_);

    // Process receiving ECUs after CAN reception.
    lighting_->process(simulation_time_);
    bcm_->process(simulation_time_);
    abs_->process(simulation_time_);
    engine_->process(simulation_time_);
    steering_->process(simulation_time_);
    doors_->process(simulation_time_);
    transmission_->process(simulation_time_);

    updateDashboard();
}

void DashboardController::updateDashboard() {
    snapshot_ = dashboard_.snapshot(monitor_, 12);
    emit dashboardUpdated();
}

int DashboardController::ecuCount() const {
    return static_cast<int>(manager_.count());
}

int DashboardController::routeCount() const {
    return static_cast<int>(network_->routeCount());
}

QVariantList DashboardController::ecuInventory() const {
    QVariantList result;

    for (const auto& entry : manager_.all()) {
        const VirtualECU& ecu = *entry.second;

        QString state;
        switch (ecu.state()) {
        case EcuState::Online:
            state = "ONLINE";
            break;
        case EcuState::Offline:
            state = "OFFLINE";
            break;
        case EcuState::Fault:
            state = "FAULT";
            break;
        }

        QVariantMap item;
        item["id"] = static_cast<int>(ecu.id());
        item["idLabel"] = QString("ECU %1").arg(ecu.id(), 2, 10, QChar('0'));
        item["name"] = QString::fromStdString(ecu.name());
        item["type"] = QString::fromStdString(ecu.type());
        item["state"] = state;

        result.append(item);
    }

    return result;
}

QVariantMap DashboardController::selectedEcuDetails() const {
    QVariantMap details;

    const VirtualECU* ecu =
        manager_.find(static_cast<std::uint32_t>(selected_ecu_id_));

    if (!ecu) {
        details["available"] = false;
        return details;
    }

    QString state;
    switch (ecu->state()) {
    case EcuState::Online:
        state = "ONLINE";
        break;
    case EcuState::Offline:
        state = "OFFLINE";
        break;
    case EcuState::Fault:
        state = "FAULT";
        break;
    }

    details["available"] = true;
    details["id"] = static_cast<int>(ecu->id());
    details["name"] = QString::fromStdString(ecu->name());
    details["type"] = QString::fromStdString(ecu->type());
    details["state"] = state;

    QVariantList inputs;
    for (const auto& signal : ecu->inputs()) {
        QVariantMap item;
        item["name"] = QString::fromStdString(signal.first);
        item["value"] = signal.second;
        inputs.append(item);
    }

    QVariantList outputs;
    for (const auto& signal : ecu->outputs()) {
        QVariantMap item;
        item["name"] = QString::fromStdString(signal.first);
        item["value"] = signal.second;
        outputs.append(item);
    }

    details["inputs"] = inputs;
    details["outputs"] = outputs;

    return details;
}

int DashboardController::selectedEcuId() const {
    return selected_ecu_id_;
}

void DashboardController::selectEcu(int id) {
    if (!manager_.find(static_cast<std::uint32_t>(id))) {
        return;
    }

    if (selected_ecu_id_ == id) {
        return;
    }

    selected_ecu_id_ = id;
    emit dashboardUpdated();
}

qulonglong DashboardController::totalFrames() const {
    return static_cast<qulonglong>(snapshot_.total_transmitted);
}

QString DashboardController::simulationTime() const {
    return QString("%1 s").arg(simulation_time_, 0, 'f', 1);
}

QVariantList DashboardController::identifierStats() const {
    QVariantList result;

    for (const auto& entry : snapshot_.identifiers) {
        std::ostringstream id;
        id << "0x"
           << std::uppercase << std::hex
           << std::setw(3) << std::setfill('0')
           << entry.identifier;

        QVariantMap item;
        item["canId"] = QString::fromStdString(id.str());
        item["count"] = static_cast<qulonglong>(entry.transmitted);
        item["lastSeen"] =
            QString("%1 s").arg(entry.last_timestamp, 0, 'f', 1);

        result.append(item);
    }

    return result;
}

QVariantList DashboardController::recentFrames() const {
    QVariantList result;

    for (const auto& frame : snapshot_.recent_frames) {
        std::ostringstream id;
        id << "0x"
           << std::uppercase << std::hex
           << std::setw(3) << std::setfill('0')
           << frame.identifier;

        std::ostringstream data;

        for (std::size_t i = 0; i < frame.dlc; ++i) {
            if (i != 0) {
                data << " ";
            }

            data << std::uppercase << std::hex
                 << std::setw(2) << std::setfill('0')
                 << static_cast<unsigned int>(frame.data[i]);
        }

        QVariantMap item;
        item["canId"] = QString::fromStdString(id.str());
        item["dlc"] = static_cast<int>(frame.dlc);
        item["timestamp"] =
            QString("%1 s").arg(frame.timestamp, 0, 'f', 1);
        item["data"] = QString::fromStdString(data.str());

        result.append(item);
    }

    return result;
}

bool DashboardController::lowBeamActive() const {
    return lighting_->output("low_beam_active") > 0.5;
}

bool DashboardController::leftIndicatorActive() const {
    return lighting_->output("left_indicator_active") > 0.5;
}

bool DashboardController::rightIndicatorActive() const {
    return lighting_->output("right_indicator_active") > 0.5;
}

double DashboardController::rainIntensity() const {
    return rain_intensity_;
}

double DashboardController::ambientLightLux() const {
    return ambient_light_lux_;
}

int DashboardController::wiperLevel() const {
    return static_cast<int>(bcm_->output("wiper_level"));
}

bool DashboardController::automaticHeadlightsActive() const {
    return bcm_->output("headlights_on") > 0.5;
}

double DashboardController::brakePressure() const {
    return brake_pressure_;
}

bool DashboardController::wheelLockSimulation() const {
    return wheel_lock_simulation_;
}

bool DashboardController::wheelLockDetected() const {
    return abs_->output("wheel_lock_detected") > 0.5;
}

bool DashboardController::absActive() const {
    return abs_->output("abs_active") > 0.5;
}

double DashboardController::brakePressureCommand() const {
    return abs_->output("brake_pressure_command");
}

bool DashboardController::engineIgnitionRequested() const {
    return engine_ignition_requested_;
}

double DashboardController::acceleratorPedal() const {
    return accelerator_pedal_;
}

bool DashboardController::engineRunning() const {
    return engine_->output("engine_running") > 0.5;
}

double DashboardController::engineRpm() const {
    return engine_->output("engine_rpm");
}

double DashboardController::throttlePosition() const {
    return engine_->output("throttle_position");
}

double DashboardController::engineTemperatureC() const {
    return engine_->output("engine_temperature_c");
}

bool DashboardController::engineFault() const {
    return engine_->output("engine_fault") > 0.5;
}

int DashboardController::gearSelectorRequest() const {
    return gear_selector_request_;
}

double DashboardController::vehicleSpeedKph() const {
    return vehicle_speed_kph_;
}

int DashboardController::transmissionPosition() const {
    return static_cast<int>(transmission_->output("gear_position"));
}

int DashboardController::transmissionGear() const {
    return static_cast<int>(transmission_->output("transmission_gear"));
}

double DashboardController::transmissionRatio() const {
    return transmission_->output("transmission_ratio");
}

bool DashboardController::transmissionShiftInProgress() const {
    return transmission_->output("shift_in_progress") > 0.5;
}

bool DashboardController::transmissionFault() const {
    return transmission_->output("transmission_fault") > 0.5;
}

double DashboardController::steeringWheelInput() const {
    return steering_wheel_input_;
}

double DashboardController::steeringAngleDeg() const {
    return steering_->output("steering_angle_deg");
}

bool DashboardController::frontLeftDoorLocked() const {
    return doors_->output("door_fl_locked") > 0.5;
}

bool DashboardController::frontRightDoorLocked() const {
    return doors_->output("door_fr_locked") > 0.5;
}

bool DashboardController::rearLeftDoorLocked() const {
    return doors_->output("door_rl_locked") > 0.5;
}

bool DashboardController::rearRightDoorLocked() const {
    return doors_->output("door_rr_locked") > 0.5;
}

bool DashboardController::allDoorsLocked() const {
    return doors_->output("all_doors_locked") > 0.5;
}

bool DashboardController::lowBeamRequested() const {
    return low_beam_requested_;
}

bool DashboardController::leftIndicatorRequested() const {
    return left_indicator_requested_;
}

bool DashboardController::rightIndicatorRequested() const {
    return right_indicator_requested_;
}

bool DashboardController::hazardLightsRequested() const {
    return hazard_lights_requested_;
}

void DashboardController::setLowBeam(bool enabled) {
    if (low_beam_requested_ == enabled) {
        return;
    }

    low_beam_requested_ = enabled;
    updateDashboard();
}

void DashboardController::setLeftIndicator(bool enabled) {
    if (left_indicator_requested_ == enabled) {
        return;
    }

    left_indicator_requested_ = enabled;
    updateDashboard();
}

void DashboardController::setRightIndicator(bool enabled) {
    if (right_indicator_requested_ == enabled) {
        return;
    }

    right_indicator_requested_ = enabled;
    updateDashboard();
}

void DashboardController::setHazardLights(bool enabled) {
    if (hazard_lights_requested_ == enabled) {
        return;
    }

    hazard_lights_requested_ = enabled;
    updateDashboard();
}

void DashboardController::setRainIntensity(double value) {
    const double bounded = std::clamp(value, 0.0, 100.0);

    if (rain_intensity_ == bounded) {
        return;
    }

    rain_intensity_ = bounded;
    rain_sensor_->setInput("rain_intensity", rain_intensity_);
    updateDashboard();
}

void DashboardController::setAmbientLightLux(double value) {
    const double bounded = std::clamp(value, 0.0, 1000.0);

    if (ambient_light_lux_ == bounded) {
        return;
    }

    ambient_light_lux_ = bounded;
    bcm_->setInput("ambient_light_lux", ambient_light_lux_);
    updateDashboard();
}

void DashboardController::setBrakePressure(double value) {
    const double bounded = std::clamp(value, 0.0, 100.0);
    if (brake_pressure_ == bounded) return;

    brake_pressure_ = bounded;
    vehicle_->setInput("brake_pressure", brake_pressure_);
    updateDashboard();
}

void DashboardController::setWheelLockSimulation(bool enabled) {
    if (wheel_lock_simulation_ == enabled) return;

    wheel_lock_simulation_ = enabled;
    updateDashboard();
}

void DashboardController::setEngineIgnition(bool enabled) {
    if (engine_ignition_requested_ == enabled) return;

    engine_ignition_requested_ = enabled;
    updateDashboard();
}

void DashboardController::setAcceleratorPedal(double value) {
    const double bounded = std::clamp(value, 0.0, 100.0);
    if (accelerator_pedal_ == bounded) return;

    accelerator_pedal_ = bounded;
    updateDashboard();
}

void DashboardController::setGearSelector(int selector) {
    if (selector < 0 || selector > 3) return;
    if (gear_selector_request_ == selector) return;

    gear_selector_request_ = selector;
    updateDashboard();
}

void DashboardController::setVehicleSpeedKph(double value) {
    const double bounded = std::clamp(value, 0.0, 160.0);
    if (vehicle_speed_kph_ == bounded) return;

    vehicle_speed_kph_ = bounded;
    updateDashboard();
}

void DashboardController::setSteeringWheelInput(double value) {
    const double bounded = std::clamp(value, -100.0, 100.0);
    if (steering_wheel_input_ == bounded) return;

    steering_wheel_input_ = bounded;
    updateDashboard();
}

void DashboardController::setCentralLock(bool locked) {
    vehicle_->setInput("central_lock_request", locked ? 1.0 : 0.0);
    updateDashboard();
}

void DashboardController::setDoorLock(int door, bool locked) {
    static const char* requests[] = {
        "door_fl_lock_request",
        "door_fr_lock_request",
        "door_rl_lock_request",
        "door_rr_lock_request"
    };

    if (door < 0 || door >= 4) {
        return;
    }

    vehicle_->setInput(requests[door], locked ? 1.0 : 0.0);
    updateDashboard();
}

} // namespace autosim
