#include "npc.h"

void NPC::subscribe(std::shared_ptr<IFightObserver> observer)
{
   observers.push_back(observer);
}

void NPC::fight_notify(const std::shared_ptr<NPC>& defender, bool win)
{
    for (auto& w : observers) {
        if (auto o = w.lock())
            o->on_fight(shared_from_this(), defender, win);
    }
}

bool NPC::is_close(const std::shared_ptr<NPC>& other, size_t distance) const {
    return (x - other->x)*(x - other->x) + (y - other->y)*(y - other->y)
           <= distance * distance;
}

void NPC::save(std::ostream &os)
{
    os << (int)type_ << " " << x << " " << y << " " << name_ << "\n";
}

std::ostream &operator<<(std::ostream &os, const NPC &npc) {
    os << "{type=" << static_cast<int>(npc.type_)
       << ", x=" << npc.x
       << ", y=" << npc.y
       << ", name=" << npc.name_ << "}";
    return os;
}