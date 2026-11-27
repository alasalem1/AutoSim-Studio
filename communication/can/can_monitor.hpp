#ifndef AUTOSIM_CAN_MONITOR_HPP
#define AUTOSIM_CAN_MONITOR_HPP

#include "can_frame.hpp"

#include <cstddef>
#include <cstdint>
#include <deque>
#include <map>
#include <vector>

namespace autosim {

class CanMonitor {
public:
    struct FrameStatistics {
        std::size_t transmitted = 0;
        double last_timestamp = 0.0;
    };

    explicit CanMonitor(std::size_t max_history = 1000);

    void recordTransmission(const CanFrame& frame);

    std::size_t totalTransmitted() const noexcept;

    std::size_t identifierCount(
        std::uint16_t identifier
    ) const noexcept;

    const std::map<std::uint16_t, FrameStatistics>&
    statistics() const noexcept;

    const std::deque<CanFrame>& history() const noexcept;

    void clear() noexcept;

private:
    std::size_t max_history_;
    std::size_t total_transmitted_ = 0;

    std::map<std::uint16_t, FrameStatistics> statistics_;
    std::deque<CanFrame> history_;
};

} // namespace autosim

#endif
