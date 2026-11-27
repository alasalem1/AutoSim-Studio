#include "simulation_engine.hpp"

namespace autosim {

SimulationEngine::SimulationEngine(double time_step_seconds)
    : state_(SimulationState::Stopped),
      time_step_seconds_(time_step_seconds),
      elapsed_time_seconds_(0.0),
      tick_count_(0)
{
    if (time_step_seconds <= 0.0) {
        throw std::invalid_argument(
            "Simulation time step must be positive");
    }
}

void SimulationEngine::start()
{
    if (state_ == SimulationState::Running) {
        return;
    }

    state_ = SimulationState::Running;
}

void SimulationEngine::pause()
{
    if (state_ == SimulationState::Running) {
        state_ = SimulationState::Paused;
    }
}

void SimulationEngine::resume()
{
    if (state_ == SimulationState::Paused) {
        state_ = SimulationState::Running;
    }
}

void SimulationEngine::stop()
{
    state_ = SimulationState::Stopped;
}

void SimulationEngine::tick()
{
    if (state_ != SimulationState::Running) {
        return;
    }

    elapsed_time_seconds_ += time_step_seconds_;
    ++tick_count_;
}

void SimulationEngine::setTimeStep(double seconds)
{
    if (seconds <= 0.0) {
        throw std::invalid_argument(
            "Simulation time step must be positive");
    }

    time_step_seconds_ = seconds;
}

SimulationState SimulationEngine::state() const noexcept
{
    return state_;
}

double SimulationEngine::timeStep() const noexcept
{
    return time_step_seconds_;
}

double SimulationEngine::elapsedTime() const noexcept
{
    return elapsed_time_seconds_;
}

std::uint64_t SimulationEngine::tickCount() const noexcept
{
    return tick_count_;
}

} // namespace autosim
