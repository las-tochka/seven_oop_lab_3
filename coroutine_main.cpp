#include "simulation.h"
#include <iostream>

int main() {
    std::cout << "Starting NPC Battle Simulation (Coroutine mode)..." << std::endl;
    std::cout << "Game duration: 30 seconds" << std::endl;
    std::cout << "Map size: 100x100" << std::endl;
    std::cout << "Initial NPCs: 50" << std::endl;
    std::cout << "Execution mode: Coroutine (single thread)" << std::endl;
    std::cout << "\nPress Enter to start...";
    std::cin.get();

    GameSimulation simulation(SimulationMode::Coroutine);
    simulation.run();

    return 0;
}
