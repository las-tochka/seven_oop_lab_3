#include "simulation.h"

#include <thread>
#include <chrono>
#include <iostream>
#include <mutex>
#include "visitor.h"
#include <shared_mutex>

Task GameSimulation::simulation_coroutine() {
    auto start = std::chrono::steady_clock::now();

    while (running_) {
        {
            std::shared_lock lock(npcs_mutex_);
            for (auto& npc : npcs_) {
                if (!npc->isDead()) {
                    npc->move(MAP_MIN_X, MAP_MAX_X, MAP_MIN_Y, MAP_MAX_Y);
                }
            }
        }
        {
            std::shared_lock lock(npcs_mutex_);
            for (size_t i = 0; i < npcs_.size(); ++i) {
                for (size_t j = i + 1; j < npcs_.size(); ++j) {
                    auto& a = npcs_[i];
                    auto& b = npcs_[j];

                    if (a->isDead() || b->isDead()) continue;

                    int dist = std::max(a->get_kill_distance(),
                                        b->get_kill_distance());

                    if (a->is_close(b, dist) && can_kill(a, b)) {
                        int attack = roll_dice();
                        int defense = roll_dice();

                        if (attack > defense) {
                            auto v = a->create_visitor();
                            b->accept(*v);
                        }
                    }
                }
            }
        }

        if (std::chrono::steady_clock::now() - start >
            std::chrono::seconds(GAME_DURATION_SECONDS)) {
            running_ = false;
        }

        co_await std::suspend_always{};
    }
}

void GameSimulation::run_coroutine() {
    Task task = simulation_coroutine();

    while (running_) {
        task.resume();
        print_map();
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    print_map();
}
