#include "can_monitor.hpp"

#include <stdexcept>

namespace autosim {

CanMonitor::CanMonitor(std::size_t max_history)
    : max_history_(max_history) {
    if (max_history_ == 0) {
        throw std::invalid_argument(
            "CAN monitor history capacity must be greater than zero"
        );
    }
}

void CanMonitor::recordTransmission(const CanFrame& frame) {
    ++total_transmitted_;

    auto& stats = statistics_[frame.identifier()];

    ++stats.transmitted;
    stats.last_timestamp = frame.timestamp();

    if (history_.size() == max_history_) {
        history_.pop_front();
    }

    history_.push_back(frame);
}

std::size_t CanMonitor::totalTransmitted() const noexcept {
    return total_transmitted_;
}

std::size_t CanMonitor::identifierCount(
    std::uint16_t identifier
) const noexcept {
    const auto it = statistics_.find(identifier);

    if (it == statistics_.end()) {
        return 0;
    }

    return it->second.transmitted;
}

const std::map<std::uint16_t, CanMonitor::FrameStatistics>&
CanMonitor::statistics() const noexcept {
    return statistics_;
}

const std::deque<CanFrame>& CanMonitor::history() const noexcept {
    return history_;
}

void CanMonitor::clear() noexcept {
    total_transmitted_ = 0;
    statistics_.clear();
    history_.clear();
}

} // namespace autosim
