#include "../include/princess.h"
#include "../include/knight.h"
#include "../include/dragon.h"
#include "visitor.h"

void Knight::print()
{
    std::cout << *this;
}

void Knight::save(std::ostream &os)
{
    NPC::save(os);
}

bool Knight::fight(std::shared_ptr<NPC> other) {
    if (std::dynamic_pointer_cast<Princess>(other)) {
        return false; // princess does not conflict
    }
    if (auto dragon = std::dynamic_pointer_cast<Dragon>(other)) {
        dragon->die();
        fight_notify(other, true); // knight eats dragon
        return true;
    }
    if (std::dynamic_pointer_cast<Knight>(other)) {
        other->die();
        fight_notify(other, true); // knight kills knight
        return true;
    }
    // no conflict with other types
    return false;
}

std::ostream &operator<<(std::ostream &os, Knight &knight)
{
    os << "knight: " << *static_cast<NPC *>(&knight) << std::endl;
    return os;
}