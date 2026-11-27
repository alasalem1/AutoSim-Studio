#include "can_monitor.hpp"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace autosim;

int main() {
    // Scenario 1: Reject zero history capacity.
    bool invalid_capacity_rejected = false;

    try {
        CanMonitor invalid_monitor(0);
    } catch (const std::invalid_argument&) {
        invalid_capacity_rejected = true;
    }

    assert(invalid_capacity_rejected);

    // Scenario 2: Record transmitted frames.
    CanMonitor monitor(3);

    const CanFrame frame1(0x100, {0x11, 0x22}, 0.01);
    const CanFrame frame2(0x200, {0x33, 0x44}, 0.02);
    const CanFrame frame3(0x100, {0x55}, 0.03);

    monitor.recordTransmission(frame1);
    monitor.recordTransmission(frame2);
    monitor.recordTransmission(frame3);

    assert(monitor.totalTransmitted() == 3);
    assert(monitor.identifierCount(0x100) == 2);
    assert(monitor.identifierCount(0x200) == 1);
    assert(monitor.identifierCount(0x300) == 0);

    // Scenario 3: Verify last timestamp per identifier.
    assert(monitor.statistics().at(0x100).last_timestamp == 0.03);
    assert(monitor.statistics().at(0x200).last_timestamp == 0.02);

    // Scenario 4: History preserves transmission order.
    assert(monitor.history().size() == 3);
    assert(monitor.history().at(0).identifier() == 0x100);
    assert(monitor.history().at(1).identifier() == 0x200);
    assert(monitor.history().at(2).identifier() == 0x100);

    // Scenario 5: Oldest frame is removed when capacity is exceeded.
    const CanFrame frame4(0x300, {0xAA}, 0.04);

    monitor.recordTransmission(frame4);

    assert(monitor.totalTransmitted() == 4);
    assert(monitor.history().size() == 3);
    assert(monitor.history().front().identifier() == 0x200);
    assert(monitor.history().back().identifier() == 0x300);

    // Scenario 6: Clear monitor statistics and history.
    monitor.clear();

    assert(monitor.totalTransmitted() == 0);
    assert(monitor.statistics().empty());
    assert(monitor.history().empty());

    std::cout << "CAN monitor unit tests: PASS\n";
    std::cout << "History capacity validation: PASS\n";
    std::cout << "Transmission counters: PASS\n";
    std::cout << "Per-identifier statistics: PASS\n";
    std::cout << "Last transmission timestamps: PASS\n";
    std::cout << "Ordered frame history: PASS\n";
    std::cout << "Bounded history capacity: PASS\n";
    std::cout << "Monitor reset: PASS\n";

    return 0;
}
