#include "../include/simulation.h"
#include "../include/factory.h"
#include "../include/fight_manager.h"
#include "../include/visitor.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <cstdlib>
#include <ctime>

GameSimulation::GameSimulation() {
    std::srand(std::time(nullptr));
    generate_random_npcs();
}

GameSimulation::~GameSimulation() {
    stop();
}

void GameSimulation::generate_random_npcs() {
    std::unique_lock<std::shared_mutex> lock(npcs_mutex_);
    
    for (int i = 0; i < NUM_NPCS; ++i) {
        // Случайный тип NPC
        NpcType type = static_cast<NpcType>((rand() % 3) + 1);
        
        // Случайные координаты
        int x = rand() % (MAP_MAX_X - MAP_MIN_X + 1) + MAP_MIN_X;
        int y = rand() % (MAP_MAX_Y - MAP_MIN_Y + 1) + MAP_MIN_Y;
        
        // Уникальное имя
        std::string name = "NPC_" + std::to_string(i);
        
        auto npc = factory(type, x, y, name);
        if (npc) {
            npcs_.push_back(npc);
        }
    }
}

bool GameSimulation::can_kill(std::shared_ptr<NPC> attacker, std::shared_ptr<NPC> defender) const {
    // Используем Visitor pattern для проверки - создаем visitor и проверяем через accept
    // Это предварительная проверка перед добавлением в очередь
    auto visitor = attacker->create_visitor();
    if (visitor) {
        return defender->accept(*visitor);
    }
    return false;
}

void GameSimulation::movement_thread_func() {
    while (running_) {
        // Получаем список NPC для чтения
        set_t npcs_copy;
        {
            std::shared_lock<std::shared_mutex> read_lock(npcs_mutex_);
            npcs_copy = npcs_; // Копируем shared_ptr, не сами объекты
        }
        
        // Перемещаем всех живых NPC (изменение координат безопасно без блокировки списка)
        for (auto& npc : npcs_copy) {
            if (!npc->isDead()) {
                npc->move(MAP_MIN_X, MAP_MAX_X, MAP_MIN_Y, MAP_MAX_Y);
            }
        }
        
        // Проверяем расстояние убийства и создаем задачи для боев
        for (size_t i = 0; i < npcs_copy.size(); ++i) {
            if (npcs_copy[i]->isDead()) continue;
            
            for (size_t j = i + 1; j < npcs_copy.size(); ++j) {
                if (npcs_copy[j]->isDead()) continue;
                
                // Проверяем расстояние убийства для обоих NPC
                int kill_dist_i = npcs_copy[i]->get_kill_distance();
                int kill_dist_j = npcs_copy[j]->get_kill_distance();
                int max_kill_dist = std::max(kill_dist_i, kill_dist_j);
                
                if (npcs_copy[i]->is_close(npcs_copy[j], max_kill_dist)) {
                    // Используем FightManager (Singleton) для добавления события боя
                    // Определяем, кто атакует через Visitor pattern
                    if (can_kill(npcs_copy[i], npcs_copy[j])) {
                        FightManager::get().add_event(FightEvent(npcs_copy[i], npcs_copy[j]));
                    } else if (can_kill(npcs_copy[j], npcs_copy[i])) {
                        FightManager::get().add_event(FightEvent(npcs_copy[j], npcs_copy[i]));
                    }
                }
            }
        }
        
        // Небольшая задержка между итерациями движения
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void GameSimulation::fight_thread_func() {
    auto& fight_manager = FightManager::get();
    
    while (running_ || fight_manager.has_events()) {
        FightEvent event(nullptr, nullptr);
        
        if (fight_manager.get_event(event, running_)) {
            // Проверяем, что оба NPC еще живы
            if (event.attacker->isDead() || event.defender->isDead()) {
                continue;
            }
            
            // Бросаем кубики для атаки и защиты
            int attack_power = roll_dice();
            int defense_power = roll_dice();
            
            {
                std::lock_guard<std::mutex> cout_lock(cout_mutex_);
                std::cout << "[FIGHT] " << event.attacker->name() 
                         << " (attack: " << attack_power 
                         << ") vs " << event.defender->name()
                         << " (defense: " << defense_power << ")";
            }
            
            // Если сила атаки больше силы защиты, используем Visitor pattern для боя
            if (attack_power > defense_power) {
                // Двойная диспетчеризация через Visitor pattern - БЕЗ dynamic_cast!
                auto visitor = event.attacker->create_visitor();
                if (visitor) {
                    bool won = event.defender->accept(*visitor);
                    
                    if (won) {
                        {
                            std::lock_guard<std::mutex> cout_lock(cout_mutex_);
                            std::cout << " -> " << event.attacker->name() 
                                     << " wins!" << std::endl;
                        }
                    } else {
                        {
                            std::lock_guard<std::mutex> cout_lock(cout_mutex_);
                            std::cout << " -> " << event.defender->name() 
                                     << " survives!" << std::endl;
                        }
                    }
                }
            } else {
                {
                    std::lock_guard<std::mutex> cout_lock(cout_mutex_);
                    std::cout << " -> " << event.defender->name() 
                             << " survives!" << std::endl;
                }
            }
        }
    }
}

void GameSimulation::print_map() {
    std::lock_guard<std::mutex> cout_lock(cout_mutex_);
    
    // Очистка экрана (для Windows и Linux)
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
    
    std::cout << "\n=== GAME MAP ===" << std::endl;
    std::cout << "Map size: " << MAP_MAX_X << "x" << MAP_MAX_Y << std::endl;
    
    // Создаем упрощенную карту (масштабированную для вывода)
    const int DISPLAY_WIDTH = 50;
    const int DISPLAY_HEIGHT = 50;
    const int MAP_WIDTH = MAP_MAX_X - MAP_MIN_X + 1;
    const int MAP_HEIGHT = MAP_MAX_Y - MAP_MIN_Y + 1;
    const int SCALE_X = MAP_WIDTH / DISPLAY_WIDTH;
    const int SCALE_Y = MAP_HEIGHT / DISPLAY_HEIGHT;
    
    std::vector<std::vector<int>> display_map(DISPLAY_HEIGHT, std::vector<int>(DISPLAY_WIDTH, 0));
    // 0 = пусто, 1 = Dragon, 2 = Knight, 3 = Princess, 4 = несколько
    
    {
        std::shared_lock<std::shared_mutex> read_lock(npcs_mutex_);
        
        int alive_count = 0;
        int dragon_count = 0, knight_count = 0, princess_count = 0;
        
        for (auto& npc : npcs_) {
            if (!npc->isDead()) {
                alive_count++;
                int map_x = npc->x - MAP_MIN_X;
                int map_y = npc->y - MAP_MIN_Y;
                
                if (map_x >= 0 && map_x < MAP_WIDTH && map_y >= 0 && map_y < MAP_HEIGHT) {
                    int display_x = map_x / SCALE_X;
                    int display_y = map_y / SCALE_Y;
                    
                    if (display_x >= 0 && display_x < DISPLAY_WIDTH && 
                        display_y >= 0 && display_y < DISPLAY_HEIGHT) {
                        int type_val = static_cast<int>(npc->type_);
                        if (display_map[display_y][display_x] == 0) {
                            display_map[display_y][display_x] = type_val;
                        } else if (display_map[display_y][display_x] != type_val) {
                            display_map[display_y][display_x] = 4; // несколько типов
                        }
                    }
                    
                    switch (npc->type_) {
                        case DragonType: dragon_count++; break;
                        case KnightType: knight_count++; break;
                        case PrincessType: princess_count++; break;
                    }
                }
            }
        }
        
        std::cout << "Alive NPCs: " << alive_count 
                  << " (D:" << dragon_count 
                  << " K:" << knight_count 
                  << " P:" << princess_count << ")" << std::endl;
    }
    
    // Выводим карту
    std::cout << "\n";
    for (int y = 0; y < DISPLAY_HEIGHT; ++y) {
        for (int x = 0; x < DISPLAY_WIDTH; ++x) {
            char symbol = '.';
            switch (display_map[y][x]) {
                case 1: symbol = 'D'; break;
                case 2: symbol = 'K'; break;
                case 3: symbol = 'P'; break;
                case 4: symbol = '*'; break;
            }
            std::cout << symbol;
        }
        std::cout << std::endl;
    }
    
    std::cout << "\nLegend: D=Dragon, K=Knight, P=Princess, *=multiple, .=empty" << std::endl;
    std::cout << "================================\n" << std::endl;
}

void GameSimulation::run() {
    // Запускаем потоки
    movement_thread_ = std::thread(&GameSimulation::movement_thread_func, this);
    fight_thread_ = std::thread(&GameSimulation::fight_thread_func, this);
    
    auto start_time = std::chrono::steady_clock::now();
    auto last_print_time = start_time;
    
    // Основной цикл - вывод карты раз в секунду
    while (running_) {
        auto current_time = std::chrono::steady_clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            current_time - start_time).count();
        
        // Проверяем, прошла ли секунда с последнего вывода
        auto time_since_last_print = std::chrono::duration_cast<std::chrono::milliseconds>(
            current_time - last_print_time).count();
        
        if (time_since_last_print >= 1000) {
            print_map();
            last_print_time = current_time;
        }
        
        // Проверяем время игры
        if (elapsed >= GAME_DURATION_SECONDS) {
            running_ = false;
            break;
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    
    // Ожидаем завершения потоков
    if (movement_thread_.joinable()) {
        movement_thread_.join();
    }
    
    if (fight_thread_.joinable()) {
        fight_thread_.join();
    }
    
    // Финальный вывод карты и списка выживших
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

void GameSimulation::stop() {
    running_ = false;
    FightManager::get().notify_all();
}

