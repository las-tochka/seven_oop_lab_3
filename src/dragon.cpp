#include "../include/princess.h"
#include "../include/dragon.h"
#include "../include/knight.h"
#include "visitor.h"

void Dragon::print()
{
    std::cout << *this;
}

bool Dragon::fight(std::shared_ptr<NPC> other) {
    if (auto princess = std::dynamic_pointer_cast<Princess>(other)) {
        princess->die();
        fight_notify(princess, true);
        return true; // dragon eats princess
    }
    if (std::dynamic_pointer_cast<Knight>(other)) {
        die();
        // логируем победу рыцаря, а не поражение дракона
        auto self = shared_from_this();
        other->fight_notify(self, true);
        return false;
    }
    if (std::dynamic_pointer_cast<Dragon>(other)) {
        other->die();
        fight_notify(other, true); // dragon kills dragon
        return true;
    }
    // no conflict with other types
    return false;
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