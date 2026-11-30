#pragma once

#include "abs_ecu.hpp"
#include "bcm.hpp"
#include "can_bus.hpp"
#include "can_dashboard.hpp"
#include "can_monitor.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "engine_control_module.hpp"
#include "steering_control_module.hpp"
#include "door_control_module.hpp"
#include "transmission_control_module.hpp"
#include "event_manager.hpp"
#include "lighting_ecu.hpp"
#include "rain_sensor.hpp"
#include "vehicle_input_ecu.hpp"

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QTimer>

#include <memory>

namespace autosim {

class DashboardController : public QObject {
    Q_OBJECT

    Q_PROPERTY(int ecuCount READ ecuCount NOTIFY dashboardUpdated)
    Q_PROPERTY(int routeCount READ routeCount NOTIFY dashboardUpdated)
    Q_PROPERTY(qulonglong totalFrames READ totalFrames NOTIFY dashboardUpdated)
    Q_PROPERTY(QString simulationTime READ simulationTime NOTIFY dashboardUpdated)
    Q_PROPERTY(QVariantList identifierStats READ identifierStats NOTIFY dashboardUpdated)
    Q_PROPERTY(QVariantList recentFrames READ recentFrames NOTIFY dashboardUpdated)
    Q_PROPERTY(QVariantList ecuInventory READ ecuInventory NOTIFY dashboardUpdated)
    Q_PROPERTY(QVariantMap selectedEcuDetails READ selectedEcuDetails NOTIFY dashboardUpdated)
    Q_PROPERTY(int selectedEcuId READ selectedEcuId NOTIFY dashboardUpdated)
    Q_PROPERTY(bool lowBeamActive READ lowBeamActive NOTIFY dashboardUpdated)
    Q_PROPERTY(bool leftIndicatorActive READ leftIndicatorActive NOTIFY dashboardUpdated)
    Q_PROPERTY(bool rightIndicatorActive READ rightIndicatorActive NOTIFY dashboardUpdated)

    Q_PROPERTY(double rainIntensity READ rainIntensity NOTIFY dashboardUpdated)
    Q_PROPERTY(double ambientLightLux READ ambientLightLux NOTIFY dashboardUpdated)
    Q_PROPERTY(int wiperLevel READ wiperLevel NOTIFY dashboardUpdated)
    Q_PROPERTY(bool automaticHeadlightsActive READ automaticHeadlightsActive NOTIFY dashboardUpdated)

    Q_PROPERTY(double brakePressure READ brakePressure NOTIFY dashboardUpdated)
    Q_PROPERTY(bool wheelLockSimulation READ wheelLockSimulation NOTIFY dashboardUpdated)
    Q_PROPERTY(bool wheelLockDetected READ wheelLockDetected NOTIFY dashboardUpdated)
    Q_PROPERTY(bool absActive READ absActive NOTIFY dashboardUpdated)
    Q_PROPERTY(double brakePressureCommand READ brakePressureCommand NOTIFY dashboardUpdated)

    Q_PROPERTY(bool engineIgnitionRequested READ engineIgnitionRequested NOTIFY dashboardUpdated)
    Q_PROPERTY(double acceleratorPedal READ acceleratorPedal NOTIFY dashboardUpdated)
    Q_PROPERTY(bool engineRunning READ engineRunning NOTIFY dashboardUpdated)
    Q_PROPERTY(double engineRpm READ engineRpm NOTIFY dashboardUpdated)
    Q_PROPERTY(double throttlePosition READ throttlePosition NOTIFY dashboardUpdated)
    Q_PROPERTY(double engineTemperatureC READ engineTemperatureC NOTIFY dashboardUpdated)
    Q_PROPERTY(bool engineFault READ engineFault NOTIFY dashboardUpdated)
    Q_PROPERTY(int gearSelectorRequest READ gearSelectorRequest NOTIFY dashboardUpdated)
    Q_PROPERTY(double vehicleSpeedKph READ vehicleSpeedKph NOTIFY dashboardUpdated)
    Q_PROPERTY(int transmissionPosition READ transmissionPosition NOTIFY dashboardUpdated)
    Q_PROPERTY(int transmissionGear READ transmissionGear NOTIFY dashboardUpdated)
    Q_PROPERTY(double transmissionRatio READ transmissionRatio NOTIFY dashboardUpdated)
    Q_PROPERTY(bool transmissionShiftInProgress READ transmissionShiftInProgress NOTIFY dashboardUpdated)
    Q_PROPERTY(bool transmissionFault READ transmissionFault NOTIFY dashboardUpdated)
    Q_PROPERTY(double steeringWheelInput READ steeringWheelInput NOTIFY dashboardUpdated)
    Q_PROPERTY(double steeringAngleDeg READ steeringAngleDeg NOTIFY dashboardUpdated)

    Q_PROPERTY(bool frontLeftDoorLocked READ frontLeftDoorLocked NOTIFY dashboardUpdated)
    Q_PROPERTY(bool frontRightDoorLocked READ frontRightDoorLocked NOTIFY dashboardUpdated)
    Q_PROPERTY(bool rearLeftDoorLocked READ rearLeftDoorLocked NOTIFY dashboardUpdated)
    Q_PROPERTY(bool rearRightDoorLocked READ rearRightDoorLocked NOTIFY dashboardUpdated)
    Q_PROPERTY(bool allDoorsLocked READ allDoorsLocked NOTIFY dashboardUpdated)

    Q_PROPERTY(bool lowBeamRequested READ lowBeamRequested NOTIFY dashboardUpdated)
    Q_PROPERTY(bool leftIndicatorRequested READ leftIndicatorRequested NOTIFY dashboardUpdated)
    Q_PROPERTY(bool rightIndicatorRequested READ rightIndicatorRequested NOTIFY dashboardUpdated)
    Q_PROPERTY(bool hazardLightsRequested READ hazardLightsRequested NOTIFY dashboardUpdated)

    Q_PROPERTY(bool simulationRunning READ simulationRunning NOTIFY dashboardUpdated)
    Q_PROPERTY(bool simulationPaused READ simulationPaused NOTIFY dashboardUpdated)
    Q_PROPERTY(QString simulationStatus READ simulationStatus NOTIFY dashboardUpdated)

public:
    explicit DashboardController(QObject* parent = nullptr);

    int ecuCount() const;
    int routeCount() const;
    qulonglong totalFrames() const;
    QString simulationTime() const;

    QVariantList identifierStats() const;
    QVariantList recentFrames() const;
    QVariantList ecuInventory() const;
    QVariantMap selectedEcuDetails() const;
    int selectedEcuId() const;

    bool lowBeamActive() const;
    bool leftIndicatorActive() const;
    bool rightIndicatorActive() const;

    double rainIntensity() const;
    double ambientLightLux() const;
    int wiperLevel() const;
    bool automaticHeadlightsActive() const;

    double brakePressure() const;
    bool wheelLockSimulation() const;
    bool wheelLockDetected() const;
    bool absActive() const;
    double brakePressureCommand() const;

    bool engineIgnitionRequested() const;
    double acceleratorPedal() const;
    bool engineRunning() const;
    double engineRpm() const;
    double throttlePosition() const;
    double engineTemperatureC() const;
    bool engineFault() const;
    int gearSelectorRequest() const;
    double vehicleSpeedKph() const;
    int transmissionPosition() const;
    int transmissionGear() const;
    double transmissionRatio() const;
    bool transmissionShiftInProgress() const;
    bool transmissionFault() const;
    double steeringWheelInput() const;
    double steeringAngleDeg() const;

    bool frontLeftDoorLocked() const;
    bool frontRightDoorLocked() const;
    bool rearLeftDoorLocked() const;
    bool rearRightDoorLocked() const;
    bool allDoorsLocked() const;

    bool lowBeamRequested() const;
    bool leftIndicatorRequested() const;
    bool rightIndicatorRequested() const;
    bool hazardLightsRequested() const;

    bool simulationRunning() const;
    bool simulationPaused() const;
    QString simulationStatus() const;

    Q_INVOKABLE void startSimulation();
    Q_INVOKABLE void pauseSimulation();
    Q_INVOKABLE void resumeSimulation();
    Q_INVOKABLE void resetSimulation();

    Q_INVOKABLE void setLowBeam(bool enabled);
    Q_INVOKABLE void setLeftIndicator(bool enabled);
    Q_INVOKABLE void setRightIndicator(bool enabled);
    Q_INVOKABLE void setHazardLights(bool enabled);
    Q_INVOKABLE void setRainIntensity(double value);
    Q_INVOKABLE void setAmbientLightLux(double value);
    Q_INVOKABLE void setBrakePressure(double value);
    Q_INVOKABLE void setWheelLockSimulation(bool enabled);
    Q_INVOKABLE void setEngineIgnition(bool enabled);
    Q_INVOKABLE void setAcceleratorPedal(double value);
    Q_INVOKABLE void setGearSelector(int selector);
    Q_INVOKABLE void setVehicleSpeedKph(double value);
    Q_INVOKABLE void setSteeringWheelInput(double value);
    Q_INVOKABLE void setCentralLock(bool locked);
    Q_INVOKABLE void setDoorLock(int door, bool locked);
    Q_INVOKABLE void selectEcu(int id);

signals:
    void dashboardUpdated();

private slots:
    void advanceSimulation();

private:
    void configureSimulation();
    void updateDashboard();

    EventManager events_;
    EcuManager manager_;
    CanBus bus_;
    CanMonitor monitor_{500};

    std::unique_ptr<EcuCanNetwork> network_;

    VehicleInputECU* vehicle_ = nullptr;
    LightingECU* lighting_ = nullptr;
    RainSensorECU* rain_sensor_ = nullptr;
    BodyControlModule* bcm_ = nullptr;
    ABSECU* abs_ = nullptr;
    EngineControlModule* engine_ = nullptr;
    SteeringControlModule* steering_ = nullptr;
    DoorControlModule* doors_ = nullptr;
    TransmissionControlModule* transmission_ = nullptr;

    double rain_intensity_ = 0.0;
    double ambient_light_lux_ = 1000.0;
    double brake_pressure_ = 0.0;
    bool wheel_lock_simulation_ = false;
    bool engine_ignition_requested_ = false;
    double accelerator_pedal_ = 0.0;
    int gear_selector_request_ = 0;
    double vehicle_speed_kph_ = 0.0;
    double steering_wheel_input_ = 0.0;

    CanDashboard dashboard_;
    CanDashboardSnapshot snapshot_;

    QTimer timer_;
    double simulation_time_ = 0.0;
    unsigned long long tick_count_ = 0;
    bool paused_ = false;

    bool low_beam_requested_ = true;
    bool left_indicator_requested_ = false;
    bool right_indicator_requested_ = false;
    bool hazard_lights_requested_ = false;
    int selected_ecu_id_ = 2;
};

} // namespace autosim
