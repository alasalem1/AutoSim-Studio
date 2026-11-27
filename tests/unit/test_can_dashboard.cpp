#include "can_dashboard.hpp"

#include <cassert>
#include <iostream>

using namespace autosim;

int main() {
    CanMonitor monitor(10);

    monitor.recordTransmission(
        CanFrame(0x100, {0x11, 0x22}, 0.01)
    );

    monitor.recordTransmission(
        CanFrame(0x200, {0x33, 0x44}, 0.02)
    );

    monitor.recordTransmission(
        CanFrame(0x100, {0x55, 0x66}, 0.03)
    );

    monitor.recordTransmission(
        CanFrame(0x300, {0xAA}, 0.04)
    );

    CanDashboard dashboard;

    const auto view = dashboard.snapshot(monitor, 3);

    // Total frame count.
    assert(view.total_transmitted == 4);

    // Identifier statistics.
    assert(view.identifiers.size() == 3);

    assert(view.identifiers[0].identifier == 0x100);
    assert(view.identifiers[0].transmitted == 2);
    assert(view.identifiers[0].last_timestamp == 0.03);

    assert(view.identifiers[1].identifier == 0x200);
    assert(view.identifiers[1].transmitted == 1);

    assert(view.identifiers[2].identifier == 0x300);
    assert(view.identifiers[2].transmitted == 1);

    // Recent frame history.
    assert(view.recent_frames.size() == 3);

    assert(view.recent_frames[0].identifier == 0x200);
    assert(view.recent_frames[0].timestamp == 0.02);

    assert(view.recent_frames[1].identifier == 0x100);
    assert(view.recent_frames[1].timestamp == 0.03);

    assert(view.recent_frames[2].identifier == 0x300);
    assert(view.recent_frames[2].timestamp == 0.04);

    // CAN payload information.
    assert(view.recent_frames[0].dlc == 2);
    assert(view.recent_frames[0].data[0] == 0x33);
    assert(view.recent_frames[0].data[1] == 0x44);

    // Limit of zero returns no recent frames.
    const auto empty_view = dashboard.snapshot(monitor, 0);
    assert(empty_view.total_transmitted == 4);
    assert(empty_view.recent_frames.empty());

    // A limit larger than history returns all available frames.
    const auto full_view = dashboard.snapshot(monitor, 100);
    assert(full_view.recent_frames.size() == 4);

    std::cout << "CAN dashboard unit tests: PASS\n";
    std::cout << "Total transmission overview: PASS\n";
    std::cout << "Per-identifier statistics: PASS\n";
    std::cout << "Recent frame history: PASS\n";
    std::cout << "CAN payload visualization data: PASS\n";
    std::cout << "Recent history limit: PASS\n";

    return 0;
}
