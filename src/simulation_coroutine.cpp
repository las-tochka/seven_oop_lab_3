#include "coroutine_task.h"
#include "fight_manager.h"
#include "npc.h"
#include <chrono>
#include <thread>

Task game_logic_coroutine(set_t& npcs,
                          std::shared_mutex& npcs_mutex,
                          std::atomic<bool>& running)
{
    while (running) {

        // ---------- MOVE ----------
        {
            std::unique_lock lock(npcs_mutex);
            for (auto& npc : npcs)
                if (!npc->isDead())
                    npc->move(0, 100, 0, 100);
        }
        co_yield;

        // ---------- DETECT FIGHTS ----------
        {
            std::shared_lock lock(npcs_mutex);
            for (size_t i = 0; i < npcs.size(); ++i) {
                for (size_t j = i + 1; j < npcs.size(); ++j) {
                    if (npcs[i]->isDead() || npcs[j]->isDead()) continue;

                    int dist = std::max(
                        npcs[i]->get_kill_distance(),
                        npcs[j]->get_kill_distance()
                    );

                    if (npcs[i]->is_close(npcs[j], dist)) {
                        auto v = npcs[i]->create_visitor();
                        if (v && npcs[j]->accept(*v)) {
                            // kill happened
                        }
                    }
                }
            }
        }
        co_yield;

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
