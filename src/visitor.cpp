#include "../include/visitor.h"
#include "../include/npc.h"
#include "../include/dragon.h"
#include "../include/knight.h"
#include "../include/princess.h"

bool AttackVisitor::visit(Dragon& dragon) {
    auto target = dragon.shared_from_this();
    if (attacker_)
        return attacker_->fight(target);
    return false;
}

bool AttackVisitor::visit(Knight& knight) {
    auto target = knight.shared_from_this();
    if (attacker_)
        return attacker_->fight(target);
    return false;
}

bool AttackVisitor::visit(Princess& princess) {
    auto target = princess.shared_from_this();
    if (attacker_)
        return attacker_->fight(target);
    return false;
}