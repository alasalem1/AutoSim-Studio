#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace autosim {

class Scheduler {
public:
    using TaskCallback = std::function<void(double)>;

    std::uint64_t schedulePeriodic(
        const std::string& name,
        double period_seconds,
        TaskCallback callback,
        double first_execution_time = 0.0
    );

    void runDueTasks(double current_time);

    std::size_t taskCount() const noexcept;

private:
    struct PeriodicTask {
        std::uint64_t id;
        std::string name;
        double period;
        double next_execution;
        TaskCallback callback;
    };

    std::vector<PeriodicTask> tasks_;
    std::uint64_t next_task_id_ = 1;
};

} // namespace autosim
