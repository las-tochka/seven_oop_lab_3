#pragma once
#include "npc.h"

struct Knight : public NPC
{
    Knight(int x, int y, const std::string& name) : NPC(KnightType, x, y, name) {}
    // Knight(std::istream &is);
    ~Knight() override = default;
    bool accept(AttackVisitor& visitor) override { return visitor.visit(*this); }
    void print() override;
    void save(std::ostream &os) override;
    bool fight(std::shared_ptr<NPC> other) override;
    friend std::ostream &operator<<(std::ostream &os, Knight &knight);
};