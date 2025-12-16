#pragma once
#include "npc.h"

struct Dragon : public NPC
{
    Dragon(int x, int y, const std::string& name) : NPC(DragonType, x, y, name) {}
    ~Dragon() override = default;

    bool accept(AttackVisitor& visitor) override { return visitor.visit(*this); }
    void print() override;

    bool fight(std::shared_ptr<NPC> other) override;
    void save(std::ostream &os) override;

    friend std::ostream &operator<<(std::ostream &os, Dragon &dragon);
};