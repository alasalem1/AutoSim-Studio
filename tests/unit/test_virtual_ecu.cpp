#include "bcm.hpp"
#include "ecu_manager.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

using namespace autosim;

void check(bool condition, const char* message)
{
    if (!condition) {
        std::cerr << "[FAIL] " << message << '\n';
        std::exit(EXIT_FAILURE);
    }

    std::cout << "[PASS] " << message << '\n';
}

int main()
{
    EventManager events;
    EcuManager manager;

    auto bcm = std::make_unique<BodyControlModule>(1, events);

    auto& registered = manager.registerEcu(std::move(bcm));

    check(manager.count() == 1,
          "BCM registered successfully");

    check(registered.id() == 1,
          "ECU identifier is correct");

    check(registered.state() == EcuState::Offline,
          "Initial ECU state is OFFLINE");

    registered.start(0.0);

    check(registered.state() == EcuState::Online,
          "ECU starts successfully");

    auto* ecu = manager.find(1);

    check(ecu != nullptr,
          "ECU can be retrieved by identifier");

    check(manager.find(99) == nullptr,
          "Unknown ECU identifier returns null");

    ecu->setInput("ambient_light_lux", 50.0);
    ecu->setInput("rain_intensity", 10.0);

    manager.processAll(0.01);

    check(ecu->output("headlights_on") == 1.0,
          "BCM activates headlights in low light");

    check(ecu->output("wiper_level") == 0.0,
          "Wipers remain off without rain");

    ecu->setInput("ambient_light_lux", 500.0);
    ecu->setInput("rain_intensity", 70.0);

    manager.processAll(0.02);

    check(ecu->output("headlights_on") == 0.0,
          "BCM deactivates headlights in daylight");

    check(ecu->output("wiper_level") == 2.0,
          "BCM selects medium wiper speed");

    ecu->setInput("rain_intensity", 90.0);

    manager.processAll(0.03);

    check(ecu->output("wiper_level") == 3.0,
          "BCM selects high wiper speed");

    ecu->setInput("rain_intensity", 40.0);

    manager.processAll(0.04);

    check(ecu->output("wiper_level") == 1.0,
          "BCM selects low wiper speed");

    check(events.pendingCount() > 0,
          "ECU publishes lifecycle and output events");

    ecu->setFault(0.05);

    check(ecu->state() == EcuState::Fault,
          "ECU fault state is activated");

    ecu->setInput("ambient_light_lux", 10.0);

    manager.processAll(0.06);

    check(ecu->output("headlights_on") == 0.0,
          "Faulted ECU does not process new inputs");

    bool restart_rejected = false;

    try {
        ecu->start(0.07);
    } catch (const std::logic_error&) {
        restart_rejected = true;
    }

    check(restart_rejected,
          "Faulted ECU cannot restart without recovery");

    bool invalid_input_rejected = false;

    try {
        ecu->setInput(
            "invalid",
            std::numeric_limits<double>::infinity()
        );
    } catch (const std::invalid_argument&) {
        invalid_input_rejected = true;
    }

    check(invalid_input_rejected,
          "Non-finite ECU inputs are rejected");

    std::cout << "\nAll Virtual ECU tests passed.\n";

    return EXIT_SUCCESS;
}
