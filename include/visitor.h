#pragma once
#include <memory>

// class NPC;
class Dragon;
class Knight;
class Princess;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual bool visit(Dragon&) = 0;
    virtual bool visit(Knight&) = 0;
    virtual bool visit(Princess&) = 0;
};

class AttackVisitor : public Visitor {
private:
    std::shared_ptr<class NPC> attacker_;
    
public:
    explicit AttackVisitor(std::shared_ptr<NPC> attacker)
        : attacker_(std::move(attacker)) {}
    bool visit(Dragon& dragon) override;
    bool visit(Knight& knight) override;
    bool visit(Princess& princess) override;
};