#pragma once
#include "npc.h"
#include <memory>

struct Princess : public NPC
{
    Princess(int x, int y, const std::string& name) : NPC(PrincessType, x, y, name) {}
    ~Princess() override = default;
    
    bool accept(AttackVisitor& visitor) override;
    std::unique_ptr<AttackVisitor> create_visitor() override;
    void print() override;

    int get_move_distance() const override { return 2; }
    int get_kill_distance() const override { return 3; }
    
    // Double dispatch fight methods - БЕЗ dynamic_cast!
    bool fight(std::shared_ptr<Dragon> other) override;
    bool fight(std::shared_ptr<Knight> other) override;
    bool fight(std::shared_ptr<Princess> other) override;
    
    void save(std::ostream &os) override;
    friend std::ostream &operator<<(std::ostream &os, Princess &princess);
};