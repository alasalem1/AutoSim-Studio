#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <queue>
#include <string>
#include <vector>

namespace autosim {

struct SimulationEvent {
    double timestamp;
    std::string type;
    std::string source;
    std::string payload;
    std::uint64_t sequence;
};

class EventManager {
public:
    void publish(
        double timestamp,
        const std::string& type,
        const std::string& source,
        const std::string& payload
    );

    std::optional<SimulationEvent> getNextEvent();

    std::size_t pendingCount() const noexcept;

    bool empty() const noexcept;

    void clear() noexcept;

private:
    struct EventComparator {
        bool operator()(
            const SimulationEvent& lhs,
            const SimulationEvent& rhs
        ) const noexcept {
            if (lhs.timestamp != rhs.timestamp) {
                return lhs.timestamp > rhs.timestamp;
            }

            return lhs.sequence > rhs.sequence;
        }
    };

    std::priority_queue<
        SimulationEvent,
        std::vector<SimulationEvent>,
        EventComparator
    > events_;

    std::uint64_t next_sequence_ = 0;
};

} // namespace autosim
