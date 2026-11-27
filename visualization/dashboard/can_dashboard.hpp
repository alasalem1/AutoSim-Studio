#ifndef AUTOSIM_CAN_DASHBOARD_HPP
#define AUTOSIM_CAN_DASHBOARD_HPP

#include "can_monitor.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace autosim {

struct CanIdentifierSummary {
    std::uint16_t identifier;
    std::size_t transmitted;
    double last_timestamp;
};

struct CanFrameSummary {
    std::uint16_t identifier;
    std::uint8_t dlc;
    double timestamp;
    std::array<std::uint8_t, CanFrame::MAX_DLC> data;
};

struct CanDashboardSnapshot {
    std::size_t total_transmitted = 0;

    std::vector<CanIdentifierSummary> identifiers;
    std::vector<CanFrameSummary> recent_frames;
};

class CanDashboard {
public:
    CanDashboardSnapshot snapshot(
        const CanMonitor& monitor,
        std::size_t recent_limit = 10
    ) const;
};

} // namespace autosim

#endif
