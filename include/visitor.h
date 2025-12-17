#pragma once
#include <memory>

// Forward declarations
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
    // Храним attacker как конкретные типы - БЕЗ dynamic_cast!
    std::shared_ptr<Dragon> dragon_attacker_;
    std::shared_ptr<Knight> knight_attacker_;
    std::shared_ptr<Princess> princess_attacker_;
    
public:
    // Перегрузка конструкторов для каждого типа attacker - двойная диспетчеризация
    explicit AttackVisitor(std::shared_ptr<Dragon> attacker);
    explicit AttackVisitor(std::shared_ptr<Knight> attacker);
    explicit AttackVisitor(std::shared_ptr<Princess> attacker);
    
    // Двойная диспетчеризация: visit() знает тип defender, 
    // а attacker известен через поля класса (без dynamic_cast!)
    bool visit(Dragon& dragon) override;
    bool visit(Knight& knight) override;
    bool visit(Princess& princess) override;
};
