#include "../include/princess.h"
#include "../include/dragon.h"
#include "../include/knight.h"
#include "visitor.h"

void Princess::print()
{
    std::cout << *this;
}

bool Princess::fight(std::shared_ptr<NPC> other) {
    if (std::dynamic_pointer_cast<Dragon>(other)) {
        die();
        // логируем победу дракона, а не поражение принцессы
        auto self = shared_from_this();
        other->fight_notify(self, true);
        return false;
    }
    // no conflicts with knights or other princesses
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