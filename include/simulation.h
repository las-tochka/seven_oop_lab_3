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

class GameSimulation {
private:
    // Константы карты
    static constexpr int MAP_MIN_X = 0;
    static constexpr int MAP_MAX_X = 100;
    static constexpr int MAP_MIN_Y = 0;
    static constexpr int MAP_MAX_Y = 100;
    static constexpr int GAME_DURATION_SECONDS = 30;
    static constexpr int NUM_NPCS = 50;
    
    // Разделяемые данные
    set_t npcs_;
    std::shared_mutex npcs_mutex_; // Для чтения/записи списка NPC
    
    // FightManager используется как Singleton, очередь там
    
    // Мьютекс для вывода
    std::mutex cout_mutex_;
    
    // Флаги управления потоками
    std::atomic<bool> running_{true};
    
    // Потоки
    std::thread movement_thread_;
    std::thread fight_thread_;
    
    // Бросок кубика (1-6)
    int roll_dice() const {
        return (rand() % 6) + 1;
    }
    
    // Проверка, может ли один NPC убить другого (логика из fight)
    bool can_kill(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) const;
    
    // Поток движения
    void movement_thread_func();
    
    // Поток боев
    void fight_thread_func();
    
    // Вывод карты
    void print_map();

    void start_coroutine();
    void stop_coroutine();

public:
    GameSimulation();
    ~GameSimulation();
    
    void run();
    void stop();
    
    // Генерация случайных NPC
    void generate_random_npcs();
};

#endif // SIMULATION_H

