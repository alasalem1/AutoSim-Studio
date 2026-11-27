#include "can_dashboard.hpp"

#include <algorithm>

namespace autosim {

CanDashboardSnapshot CanDashboard::snapshot(
    const CanMonitor& monitor,
    std::size_t recent_limit
) const {
    CanDashboardSnapshot result;

    result.total_transmitted = monitor.totalTransmitted();

    // Collect statistics in ascending CAN identifier order.
    for (const auto& entry : monitor.statistics()) {
        result.identifiers.push_back({
            entry.first,
            entry.second.transmitted,
            entry.second.last_timestamp
        });
    }

    // Select the most recent frames while preserving their order.
    const auto& history = monitor.history();

    const std::size_t frame_count = std::min(
        recent_limit,
        history.size()
    );

    const std::size_t start_index =
        history.size() - frame_count;

    for (std::size_t i = start_index; i < history.size(); ++i) {
        const CanFrame& frame = history[i];

        result.recent_frames.push_back({
            frame.identifier(),
            frame.dlc(),
            frame.timestamp(),
            frame.data()
        });
    }

    return result;
}

} // namespace autosim
