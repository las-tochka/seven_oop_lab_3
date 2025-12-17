#include "simulation.h"

#include <thread>
#include <chrono>
#include <iostream>
#include <mutex>
#include <shared_mutex>

void GameSimulation::run_threads() {
    movement_thread_ = std::thread(&GameSimulation::movement_thread_func, this);
    fight_thread_ = std::thread(&GameSimulation::fight_thread_func, this);
    
    auto start_time = std::chrono::steady_clock::now();
    auto last_print_time = start_time;
    while (running_) {
        auto current_time = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            current_time - start_time).count();
        
        auto time_since_last_print = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - last_print_time).count();
        
        if (time_since_last_print >= 1000) {
            print_map();
            last_print_time = current_time;
        }
    
        if (elapsed >= GAME_DURATION_SECONDS) {
            running_ = false;
            break;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    if (movement_thread_.joinable()) {
        movement_thread_.join();
    }
    
    if (fight_thread_.joinable()) {
        fight_thread_.join();
    }
    
    print_map();
    
    {
        std::lock_guard<std::mutex> cout_lock(cout_mutex_);
        std::cout << "\n=== GAME OVER ===" << std::endl;
        std::cout << "Survivors:" << std::endl;
    }
    
    {
        std::shared_lock<std::shared_mutex> read_lock(npcs_mutex_);
        for (auto& npc : npcs_) {
            if (!npc->isDead()) {
                std::lock_guard<std::mutex> cout_lock(cout_mutex_);
                std::cout << "  - " << npc->name() << " (" 
                         << (npc->type_ == DragonType ? "Dragon" : 
                             npc->type_ == KnightType ? "Knight" : "Princess")
                         << ") at (" << npc->x << ", " << npc->y << ")" << std::endl;
            }
        }
    }
    
    {
        std::lock_guard<std::mutex> cout_lock(cout_mutex_);
        std::cout << "=================" << std::endl;
    }
}