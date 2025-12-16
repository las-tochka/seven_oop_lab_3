#pragma once
#include "npc.h"

struct Princess : public NPC
{
    Princess(int x, int y, const std::string& name) : NPC(PrincessType, x, y, name) {}
    // Princess(std::istream &is);
    ~Princess() override = default;
    bool accept(AttackVisitor& visitor) override { return visitor.visit(*this); }
    void print() override;

    bool fight(std::shared_ptr<NPC> other) override;
    void save(std::ostream &os) override;
    friend std::ostream &operator<<(std::ostream &os, Princess &princess);
};