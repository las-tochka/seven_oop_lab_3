#ifndef NPC_H
#define NPC_H
#include <iostream>
#include <vector>
#include <memory>
#include <set>
#include <string>
#include "visitor.h"

class NPC;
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
    bool dead = false;
    bool isDead() const { return dead; }
    void die() { dead = true; }

    void subscribe(std::shared_ptr<IFightObserver>observer );
    void fight_notify(const std::shared_ptr<NPC>& defender,bool win);
    virtual bool is_close(const std::shared_ptr<NPC> &other, size_t distance) const;

    virtual bool accept(AttackVisitor& visitor) = 0;
    
    virtual bool fight(std::shared_ptr<NPC> other) = 0;
    virtual void print() = 0;

    virtual void save(std::ostream &os);

    friend std::ostream &operator<<(std::ostream &os, const NPC &npc);

    NpcType type_;
    int x, y;
    std::string name_;
    std::vector<std::weak_ptr<IFightObserver>> observers;
};

#endif // NPC_H