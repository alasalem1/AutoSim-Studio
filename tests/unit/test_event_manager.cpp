#include "event_manager.hpp"

#include <cstdlib>
#include <iostream>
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
    EventManager manager;

    check(manager.empty(), "Initial event queue is empty");

    manager.publish(2.0, "SENSOR_UPDATE", "RAIN_SENSOR", "80");
    manager.publish(1.0, "ECU_START", "BCM", "START");
    manager.publish(1.0, "LIGHT_UPDATE", "LIGHTING_ECU", "ON");

    check(manager.pendingCount() == 3,
          "Three events successfully published");

    auto first = manager.getNextEvent();

    check(first && first->type == "ECU_START",
          "Earliest event is processed first");

    auto second = manager.getNextEvent();

    check(second && second->type == "LIGHT_UPDATE",
          "Equal timestamps preserve publication order");

    auto third = manager.getNextEvent();

    check(third && third->type == "SENSOR_UPDATE",
          "Latest event is processed last");

    check(manager.empty(), "Queue is empty after processing");

    check(!manager.getNextEvent().has_value(),
          "Empty queue returns no event");

    manager.publish(3.0, "TEST", "TEST_ECU", "DATA");
    manager.clear();

    check(manager.empty(), "Clear removes pending events");

    bool invalid_rejected = false;

    try {
        manager.publish(-1.0, "INVALID", "TEST", "");
    } catch (const std::invalid_argument&) {
        invalid_rejected = true;
    }

    check(invalid_rejected, "Negative timestamps are rejected");

    std::cout << "\nAll Event Manager tests passed.\n";

    return EXIT_SUCCESS;
}
