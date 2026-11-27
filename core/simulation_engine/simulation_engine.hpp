#pragma once

#include <cstdint>
#include <stdexcept>

namespace autosim {

enum class SimulationState {
    Stopped,
    Running,
    Paused
};

class SimulationEngine {
public:
    explicit SimulationEngine(double time_step_seconds = 0.01);

    void start();
    void pause();
    void resume();
    void stop();
    void tick();

    void setTimeStep(double seconds);

    SimulationState state() const noexcept;
    double timeStep() const noexcept;
    double elapsedTime() const noexcept;
    std::uint64_t tickCount() const noexcept;

private:
    SimulationState state_;
    double time_step_seconds_;
    double elapsed_time_seconds_;
    std::uint64_t tick_count_;
};

} // namespace autosim
