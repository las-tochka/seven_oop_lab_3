#include "../include/princess.h"
#include "../include/dragon.h"
#include "../include/knight.h"
#include "visitor.h"

void Dragon::print()
{
    std::cout << *this;
}

bool Dragon::accept(AttackVisitor& visitor) {
    return visitor.visit(*this);
}

std::unique_ptr<AttackVisitor> Dragon::create_visitor() {
    return std::make_unique<AttackVisitor>(std::static_pointer_cast<Dragon>(shared_from_this()));
}

// Double dispatch fight methods - БЕЗ dynamic_cast!
bool Dragon::fight(std::shared_ptr<Dragon> other) {
    // Dragon убивает Dragon
    other->die();
    fight_notify(other, true);
    return true;
}

bool Dragon::fight(std::shared_ptr<Knight> other) {
    // Dragon проигрывает Knight
    die();
    auto self = shared_from_this();
    other->fight_notify(self, true);
    return false;
}

bool Dragon::fight(std::shared_ptr<Princess> other) {
    // Dragon убивает Princess
    other->die();
    fight_notify(other, true);
    return true;
}

void Dragon::save(std::ostream &os) 
{
    NPC::save(os);
}

std::ostream &operator<<(std::ostream &os, Dragon &dragon)
{
    os << "dragon: " << *static_cast<NPC *>(&dragon) << std::endl;
    return os;
}
