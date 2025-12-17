#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/dragon.h"
#include "visitor.h"

void Knight::print()
{
    std::cout << *this;
}

bool Knight::accept(AttackVisitor& visitor) {
    return visitor.visit(*this);
}

std::unique_ptr<AttackVisitor> Knight::create_visitor() {
    return std::make_unique<AttackVisitor>(std::static_pointer_cast<Knight>(shared_from_this()));
}

void Knight::save(std::ostream &os)
{
    NPC::save(os);
}

// Double dispatch fight methods - БЕЗ dynamic_cast!
bool Knight::fight(std::shared_ptr<Dragon> other) {
    // Knight побеждает Dragon
    other->die();
    fight_notify(other, true);
    return true;
}

bool Knight::fight(std::shared_ptr<Knight> other) {
    // Knight убивает Knight
    other->die();
    fight_notify(other, true);
    return true;
}

bool Knight::fight(std::shared_ptr<Princess> other) {
    // Knight не конфликтует с Princess
    return false;
}

std::ostream &operator<<(std::ostream &os, Knight &knight)
{
    os << "knight: " << *static_cast<NPC *>(&knight) << std::endl;
    return os;
}
