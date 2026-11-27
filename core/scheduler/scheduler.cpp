#include "scheduler.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace autosim {

std::uint64_t Scheduler::schedulePeriodic(
    const std::string& name,
    double period_seconds,
    TaskCallback callback,
    double first_execution_time
) {
    if (name.empty()) {
        throw std::invalid_argument("Task name cannot be empty");
    }

    if (!std::isfinite(period_seconds) || period_seconds <= 0.0) {
        throw std::invalid_argument("Task period must be positive and finite");
    }

    if (!std::isfinite(first_execution_time) ||
        first_execution_time < 0.0) {
        throw std::invalid_argument(
            "First execution time must be finite and non-negative");
    }

    if (!callback) {
        throw std::invalid_argument("Task callback cannot be empty");
    }

    const auto id = next_task_id_++;

    tasks_.push_back({
        id,
        name,
        period_seconds,
        first_execution_time,
        std::move(callback)
    });

    return id;
}

void Scheduler::runDueTasks(double current_time)
{
    if (!std::isfinite(current_time) || current_time < 0.0) {
        throw std::invalid_argument(
            "Current time must be finite and non-negative");
    }

    constexpr double epsilon = 1e-9;

    for (auto& task : tasks_) {
        while (task.next_execution <= current_time + epsilon) {
            const double execution_time = task.next_execution;

            // Advance before invoking the callback to avoid
            // repeating the same scheduled execution.
            task.next_execution += task.period;

            task.callback(execution_time);
        }
    }
}

std::size_t Scheduler::taskCount() const noexcept
{
    return tasks_.size();
}

} // namespace autosim
