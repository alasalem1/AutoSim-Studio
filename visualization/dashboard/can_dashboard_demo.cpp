#include "can_bus.hpp"
#include "can_dashboard.hpp"
#include "can_monitor.hpp"
#include "ecu_can_network.hpp"
#include "ecu_manager.hpp"
#include "event_manager.hpp"
#include "lighting_ecu.hpp"
#include "vehicle_input_ecu.hpp"

#include <iomanip>
#include <iostream>
#include <memory>

using namespace autosim;

int main() {
    EventManager events;
    EcuManager manager;
    CanBus bus;
    CanMonitor monitor(100);

    auto vehicle = std::make_unique<VehicleInputECU>(events);
    auto lighting = std::make_unique<LightingECU>(events);

    auto* vehicle_ptr = vehicle.get();
    auto* lighting_ptr = lighting.get();

    manager.registerEcu(std::move(vehicle));
    manager.registerEcu(std::move(lighting));

    vehicle_ptr->start(0.0);
    lighting_ptr->start(0.0);

    EcuCanNetwork network(bus, manager, &monitor);

    network.registerEcu(5);
    network.registerEcu(2);

    network.addSignalRoute(
        5, 2, 0x210, "low_beam_request", "low_beam_request"
    );

    network.addSignalRoute(
        5, 2, 0x211, "left_indicator_request", "left_indicator_request"
    );

    network.addSignalRoute(
        5, 2, 0x212, "right_indicator_request", "right_indicator_request"
    );

    network.addSignalRoute(
        5, 2, 0x213, "hazard_request", "hazard_request"
    );

    // Simulate driver commands.
    vehicle_ptr->setInput("low_beam_request", 1.0);
    vehicle_ptr->setInput("left_indicator_request", 1.0);
    vehicle_ptr->setInput("right_indicator_request", 0.0);
    vehicle_ptr->setInput("hazard_request", 0.0);

    // ECU processing and CAN communication.
    vehicle_ptr->process(0.01);
    network.process(0.01);
    lighting_ptr->process(0.01);

    // Generate dashboard snapshot.
    CanDashboard dashboard;
    const auto view = dashboard.snapshot(monitor, 10);

    std::cout << "\n";
    std::cout << "============================================\n";
    std::cout << "          AUTOSIM STUDIO - CAN DASHBOARD\n";
    std::cout << "============================================\n";

    std::cout << "\nNETWORK OVERVIEW\n";
    std::cout << "--------------------------------------------\n";
    std::cout << "Registered ECU nodes : " << network.nodeCount() << "\n";
    std::cout << "Configured routes    : " << network.routeCount() << "\n";
    std::cout << "Transmitted frames   : " << view.total_transmitted << "\n";

    std::cout << "\nCAN IDENTIFIER STATISTICS\n";
    std::cout << "--------------------------------------------\n";
    std::cout << std::left
              << std::setw(15) << "CAN ID"
              << std::setw(18) << "TRANSMISSIONS"
              << "LAST TIMESTAMP\n";

    for (const auto& entry : view.identifiers) {
        std::cout << "0x"
                  << std::uppercase << std::hex
                  << std::setw(3) << std::setfill('0')
                  << entry.identifier
                  << std::dec << std::setfill(' ')
                  << std::setw(12) << ""
                  << std::setw(18) << entry.transmitted
                  << std::fixed << std::setprecision(3)
                  << entry.last_timestamp << " s\n";
    }

    std::cout << "\nRECENT CAN FRAMES\n";
    std::cout << "--------------------------------------------\n";

    for (const auto& frame : view.recent_frames) {
        std::cout << "t=" << std::fixed << std::setprecision(3)
                  << frame.timestamp << " s  "
                  << "ID=0x" << std::uppercase << std::hex
                  << std::setw(3) << std::setfill('0')
                  << frame.identifier
                  << std::dec << std::setfill(' ')
                  << "  DLC=" << static_cast<unsigned int>(frame.dlc)
                  << "  DATA=";

        for (std::size_t i = 0; i < frame.dlc; ++i) {
            std::cout << std::uppercase << std::hex
                      << std::setw(2) << std::setfill('0')
                      << static_cast<unsigned int>(frame.data[i])
                      << " ";
        }

        std::cout << std::dec << std::setfill(' ') << "\n";
    }

    std::cout << "\nLIGHTING ECU STATUS\n";
    std::cout << "--------------------------------------------\n";
    std::cout << "Low beam active     : "
              << lighting_ptr->output("low_beam_active") << "\n";
    std::cout << "Left indicator      : "
              << lighting_ptr->output("left_indicator_active") << "\n";
    std::cout << "Right indicator     : "
              << lighting_ptr->output("right_indicator_active") << "\n";

    std::cout << "\n============================================\n";
    std::cout << "          DASHBOARD UPDATE COMPLETE\n";
    std::cout << "============================================\n\n";

    return 0;
}
