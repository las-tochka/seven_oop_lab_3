#include "../include/princess.h"
#include "../include/dragon.h"
#include "../include/knight.h"
#include "visitor.h"

void Princess::print()
{
    std::cout << *this;
}

bool Princess::accept(AttackVisitor& visitor) {
    return visitor.visit(*this);
}

std::unique_ptr<AttackVisitor> Princess::create_visitor() {
    return std::make_unique<AttackVisitor>(std::static_pointer_cast<Princess>(shared_from_this()));
}

// Double dispatch fight methods - БЕЗ dynamic_cast!
bool Princess::fight(std::shared_ptr<Dragon> other) {
    // Princess проигрывает Dragon
    die();
    auto self = shared_from_this();
    other->fight_notify(self, true);
    return false;
}

bool Princess::fight(std::shared_ptr<Knight> other) {
    // Princess не конфликтует с Knight
    return false;
}

bool Princess::fight(std::shared_ptr<Princess> other) {
    // Princess не конфликтует с Princess
    return false;
}

void Princess::save(std::ostream &os) 
{
    NPC::save(os);
}

std::ostream &operator<<(std::ostream &os, Princess &princess)
{
    os << "princess: " << *static_cast<NPC *>(&princess) << std::endl;
    return os;
}
