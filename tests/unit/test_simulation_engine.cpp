#include "simulation_engine.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <stdexcept>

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
    SimulationEngine engine(0.01);

    check(engine.state() == SimulationState::Stopped,
          "Initial state is STOPPED");

    engine.tick();

    check(engine.tickCount() == 0,
          "Stopped engine does not advance");

    engine.start();
    engine.tick();

    check(engine.state() == SimulationState::Running,
          "Engine starts successfully");

    check(engine.tickCount() == 1,
          "Simulation tick increments");

    check(std::abs(engine.elapsedTime() - 0.01) < 1e-9,
          "Simulation time advances correctly");

    engine.pause();
    engine.tick();

    check(engine.state() == SimulationState::Paused,
          "Engine pauses successfully");

    check(engine.tickCount() == 1,
          "Paused engine does not advance");

    engine.resume();
    engine.tick();

    check(engine.tickCount() == 2,
          "Engine resumes successfully");

    engine.setTimeStep(0.02);
    engine.tick();

    check(std::abs(engine.elapsedTime() - 0.04) < 1e-9,
          "Configurable time step works");

    engine.stop();
    engine.tick();

    check(engine.state() == SimulationState::Stopped,
          "Engine stops successfully");

    check(engine.tickCount() == 3,
          "Stopped engine preserves simulation progress");

    bool invalid_step_rejected = false;

    try {
        engine.setTimeStep(0.0);
    } catch (const std::invalid_argument&) {
        invalid_step_rejected = true;
    }

    check(invalid_step_rejected,
          "Invalid time step is rejected");

    std::cout << "\nAll simulation engine tests passed.\n";

    return EXIT_SUCCESS;
}
