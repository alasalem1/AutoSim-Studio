#include "scheduler.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace autosim;

void check(bool condition, const char* message)
{
    if (!condition) {
        std::cerr << "[FAIL] " << message << '\n';
        std::exit(EXIT_FAILURE);
    }

    std::cout << "[PASS] " << message << '\n';
}

int main()
{
    Scheduler scheduler;

    std::vector<double> executions;

    scheduler.schedulePeriodic(
        "BCM_Update",
        0.01,
        [&executions](double time) {
            executions.push_back(time);
        }
    );

    check(scheduler.taskCount() == 1,
          "Periodic task registered");

    scheduler.runDueTasks(0.0);

    check(executions.size() == 1,
          "Task executes at initial simulation time");

    scheduler.runDueTasks(0.025);

    check(executions.size() == 3,
          "Task executes at 10ms and 20ms");

    scheduler.runDueTasks(0.05);

    check(executions.size() == 6,
          "Scheduler executes missed periodic intervals");

    check(std::abs(executions.back() - 0.05) < 1e-9,
          "Scheduled execution time is correct");

    bool invalid_rejected = false;

    try {
        scheduler.schedulePeriodic(
            "INVALID",
            0.0,
            [](double) {}
        );
    } catch (const std::invalid_argument&) {
        invalid_rejected = true;
    }

    check(invalid_rejected,
          "Zero-period tasks are rejected");

    std::cout << "\nAll Scheduler tests passed.\n";

    return EXIT_SUCCESS;
}
