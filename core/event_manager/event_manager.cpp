#include "event_manager.hpp"

#include <cmath>
#include <stdexcept>
#include <vector>

namespace autosim {

void EventManager::publish(
    double timestamp,
    const std::string& type,
    const std::string& source,
    const std::string& payload
) {
    if (!std::isfinite(timestamp) || timestamp < 0.0) {
        throw std::invalid_argument(
            "Event timestamp must be finite and non-negative");
    }

    if (type.empty()) {
        throw std::invalid_argument(
            "Event type cannot be empty");
    }

    events_.push({
        timestamp,
        type,
        source,
        payload,
        next_sequence_++
    });
}

std::optional<SimulationEvent> EventManager::getNextEvent()
{
    if (events_.empty()) {
        return std::nullopt;
    }

    SimulationEvent event = events_.top();
    events_.pop();

    return event;
}

std::size_t EventManager::pendingCount() const noexcept
{
    return events_.size();
}

bool EventManager::empty() const noexcept
{
    return events_.empty();
}

void EventManager::clear() noexcept
{
    events_ = {};

    // Preserve the sequence counter to maintain unique ordering
    // across the lifetime of this manager.
}

} // namespace autosim
