#ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>
#include <memory>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <queue>
#include <condition_variable>
#include <atomic>
#include <chrono>
#include "npc.h"
#include "simulation_made.h"
#include "coroutine.h"

class GameSimulation {
private:
    SimulationMode mode_;
    static constexpr int MAP_MIN_X = 0;
    static constexpr int MAP_MAX_X = 100;
    static constexpr int MAP_MIN_Y = 0;
    static constexpr int MAP_MAX_Y = 100;
    static constexpr int GAME_DURATION_SECONDS = 30;
    static constexpr int NUM_NPCS = 50;
    set_t npcs_;
    std::shared_mutex npcs_mutex_;

    std::mutex cout_mutex_;
    std::atomic<bool> running_{true};

    std::thread movement_thread_;
    std::thread fight_thread_;
    int roll_dice() const {
        return (rand() % 6) + 1;
    }
    bool can_kill(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) const;
    void movement_thread_func();
    
    void fight_thread_func();
    void print_map();
    void run_threads();
    void run_coroutine();

    void start_coroutine();
    void stop_coroutine();
    Task simulation_coroutine();

public:
    GameSimulation(SimulationMode mode);
    ~GameSimulation();
    
    void run();
    void stop();
    void generate_random_npcs();

    friend class GameSimulationTest;
    friend class GameSimulationCoroutineTest;
#ifdef UNIT_TEST
public:
    std::shared_mutex& get_npcs_mutex() { return npcs_mutex_; }
    set_t& get_npcs() { return npcs_; }

    static constexpr int MAP_MIN_X_TEST = MAP_MIN_X;
    static constexpr int MAP_MAX_X_TEST = MAP_MAX_X;
    static constexpr int MAP_MIN_Y_TEST = MAP_MIN_Y;
    static constexpr int MAP_MAX_Y_TEST = MAP_MAX_Y;

    bool test_can_kill(std::shared_ptr<NPC> a, std::shared_ptr<NPC> b) const {
        return can_kill(a, b);
    }

    void test_print_map() { print_map(); }
#endif
};

#endif // SIMULATION_H

