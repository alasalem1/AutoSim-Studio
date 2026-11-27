#include "simulation_engine.hpp"

#include <iomanip>
#include <iostream>

int main()
{
    autosim::SimulationEngine engine(0.01);

    std::cout << "====================================\n";
    std::cout << "       AutoSim Studio Engine\n";
    std::cout << "====================================\n";

    engine.start();

    for (int i = 0; i < 1000; ++i) {
        engine.tick();
    }

    engine.pause();

    std::cout << std::fixed << std::setprecision(3);

    std::cout << "Simulation state : PAUSED\n";
    std::cout << "Time step         : "
              << engine.timeStep() << " seconds\n";

    std::cout << "Elapsed time      : "
              << engine.elapsedTime() << " seconds\n";

    std::cout << "Tick count        : "
              << engine.tickCount() << '\n';

    std::cout << "====================================\n";
    std::cout << "Simulation completed successfully.\n";

    return 0;
}
