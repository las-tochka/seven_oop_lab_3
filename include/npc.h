#ifndef NPC_H
#define NPC_H
#include <iostream>
#include <vector>
#include <memory>
#include <set>
#include <string>
#include <mutex>

// Forward declarations
class NPC;
class Dragon;
class Knight;
class Princess;
class AttackVisitor;

using set_t = std::vector<std::shared_ptr<NPC>>;

enum NpcType
{
    DragonType = 1,
    KnightType = 2,
    PrincessType = 3
};

class IFightObserver {
public:
    virtual void on_fight(std::shared_ptr<NPC> attacker,
                          std::shared_ptr<NPC> defender,
                          bool win) = 0;
    virtual ~IFightObserver() = default;
};

struct NPC : public std::enable_shared_from_this<NPC>
{
public:
    const std::string& name() const { return name_; }

    NPC(NpcType t, int _x, int _y, const std::string& name)
        : type_(t), x(_x), y(_y), name_(name) {}
    virtual ~NPC() = default;
    
    // Thread-safe access
    mutable std::mutex mtx_;
    
    bool dead = false;
    bool isDead() const { 
        std::lock_guard<std::mutex> lck(mtx_);
        return dead; 
    }
    void die() { 
        std::lock_guard<std::mutex> lck(mtx_);
        dead = true; 
    }

    void subscribe(std::shared_ptr<IFightObserver>observer );
    void fight_notify(const std::shared_ptr<NPC>& defender,bool win);
    virtual bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;
    
    // Movement methods
    virtual int get_move_distance() const = 0;
    virtual int get_kill_distance() const = 0;
    void move(int min_x, int max_x, int min_y, int max_y);

    virtual bool accept(AttackVisitor& visitor) = 0;
    
    // Виртуальный метод для создания visitor с правильным типом attacker
    virtual std::unique_ptr<AttackVisitor> create_visitor() = 0;
    
    // Double dispatch fight methods - без dynamic_cast!
    // Каждый NPC реализует эти методы для обработки боя с каждым типом
    virtual bool fight(std::shared_ptr<Dragon> other) = 0;
    virtual bool fight(std::shared_ptr<Knight> other) = 0;
    virtual bool fight(std::shared_ptr<Princess> other) = 0;
    
    virtual void print() = 0;

    virtual void save(std::ostream &os);

    friend std::ostream &operator<<(std::ostream &os, const NPC &npc);

    NpcType type_;
    int x, y;
    std::string name_;
    std::vector<std::weak_ptr<IFightObserver>> observers;
};

#endif // NPC_H