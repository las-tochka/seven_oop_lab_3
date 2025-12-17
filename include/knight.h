#pragma once
#include "npc.h"
#include <memory>

struct Knight : public NPC
{
    Knight(int x, int y, const std::string& name) : NPC(KnightType, x, y, name) {}
    ~Knight() override = default;
    
    bool accept(AttackVisitor& visitor) override;
    std::unique_ptr<AttackVisitor> create_visitor() override;
    void print() override;
    void save(std::ostream &os) override;
    
    int get_move_distance() const override { return 3; }
    int get_kill_distance() const override { return 5; }
    
    // Double dispatch fight methods - БЕЗ dynamic_cast!
    bool fight(std::shared_ptr<Dragon> other) override;
    bool fight(std::shared_ptr<Knight> other) override;
    bool fight(std::shared_ptr<Princess> other) override;
    
    friend std::ostream &operator<<(std::ostream &os, Knight &knight);
};