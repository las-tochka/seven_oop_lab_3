#ifndef FIGHT_MANAGER_H
#define FIGHT_MANAGER_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include "npc.h"

struct FightEvent {
    std::shared_ptr<NPC> attacker;
    std::shared_ptr<NPC> defender;
    
    FightEvent(std::shared_ptr<NPC> a, std::shared_ptr<NPC> d)
        : attacker(std::move(a)), defender(std::move(d)) {}
};

// Singleton FightManager для обработки боев
class FightManager {
private:
    mutable std::mutex mtx_;
    std::queue<FightEvent> events_;
    std::condition_variable cv_;
    
    FightManager() = default;
    FightManager(const FightManager&) = delete;
    FightManager& operator=(const FightManager&) = delete;
    
public:
    static FightManager& get() {
        static FightManager instance;
        return instance;
    }
    
    void add_event(FightEvent&& event) {
        std::lock_guard<std::mutex> lck(mtx_);
        events_.push(std::move(event));
        cv_.notify_one();
    }
    
    bool get_event(FightEvent& event, bool wait = true) {
        std::unique_lock<std::mutex> lck(mtx_);
        
        if (wait) {
            cv_.wait(lck, [this] { return !events_.empty(); });
        }
        
        if (!events_.empty()) {
            event = events_.front();
            events_.pop();
            return true;
        }
        return false;
    }
    
    bool has_events() const {
        std::lock_guard<std::mutex> lck(mtx_);
        return !events_.empty();
    }
    
    void clear() {
        std::lock_guard<std::mutex> lck(mtx_);
        while (!events_.empty()) {
            events_.pop();
        }
    }

    void notify_all() {
        cv_.notify_all();
    }
};

#endif // FIGHT_MANAGER_H

