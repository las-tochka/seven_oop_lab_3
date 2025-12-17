#include "../include/visitor.h"
#include "../include/dragon.h"
#include "../include/knight.h"
#include "../include/princess.h"

AttackVisitor::AttackVisitor(std::shared_ptr<Dragon> attacker)
    : dragon_attacker_(std::move(attacker)), knight_attacker_(nullptr), princess_attacker_(nullptr) {}

AttackVisitor::AttackVisitor(std::shared_ptr<Knight> attacker)
    : dragon_attacker_(nullptr), knight_attacker_(std::move(attacker)), princess_attacker_(nullptr) {}

AttackVisitor::AttackVisitor(std::shared_ptr<Princess> attacker)
    : dragon_attacker_(nullptr), knight_attacker_(nullptr), princess_attacker_(std::move(attacker)) {}

bool AttackVisitor::visit(Dragon& dragon) {
    auto target = dragon.shared_from_this();
    auto dragon_target = std::static_pointer_cast<Dragon>(target);
    
    // Двойная диспетчеризация БЕЗ dynamic_cast:
    // знаем тип defender (Dragon) и тип attacker через поля класса
    if (dragon_attacker_) {
        return dragon_attacker_->fight(dragon_target);
    } else if (knight_attacker_) {
        return knight_attacker_->fight(dragon_target);
    } else if (princess_attacker_) {
        return princess_attacker_->fight(dragon_target);
    }
    return false;
}

bool AttackVisitor::visit(Knight& knight) {
    auto target = knight.shared_from_this();
    auto knight_target = std::static_pointer_cast<Knight>(target);
    
    if (dragon_attacker_) {
        return dragon_attacker_->fight(knight_target);
    } else if (knight_attacker_) {
        return knight_attacker_->fight(knight_target);
    } else if (princess_attacker_) {
        return princess_attacker_->fight(knight_target);
    }
    return false;
}

bool AttackVisitor::visit(Princess& princess) {
    auto target = princess.shared_from_this();
    auto princess_target = std::static_pointer_cast<Princess>(target);
    
    if (dragon_attacker_) {
        return dragon_attacker_->fight(princess_target);
    } else if (knight_attacker_) {
        return knight_attacker_->fight(princess_target);
    } else if (princess_attacker_) {
        return princess_attacker_->fight(princess_target);
    }
    return false;
}
