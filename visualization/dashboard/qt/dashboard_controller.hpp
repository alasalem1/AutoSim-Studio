#pragma once

#include "can_bus.hpp"
#include "can_dashboard.hpp"
#include "can_monitor.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "event_manager.hpp"
#include "lighting_ecu.hpp"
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
