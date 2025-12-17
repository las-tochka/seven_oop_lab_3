#include "npc.h"
#include "visitor.h"
#include "dragon.h"
#include "knight.h"
#include "princess.h"
#include <cstdlib>
#include <ctime>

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
    std::lock_guard<std::mutex> lck(mtx_);
    std::lock_guard<std::mutex> other_lck(other->mtx_);
    return (x - other->x)*(x - other->x) + (y - other->y)*(y - other->y)
           <= distance * distance;
}

void NPC::move(int min_x, int max_x, int min_y, int max_y) {
    std::lock_guard<std::mutex> lck(mtx_);
    if (dead) return; // Мертвые не передвигаются
    
    // Случайное направление движения
    int dx = (rand() % 3) - 1; // -1, 0, или 1
    int dy = (rand() % 3) - 1; // -1, 0, или 1
    
    int move_dist = get_move_distance();
    int new_x = x + dx * move_dist;
    int new_y = y + dy * move_dist;
    
    // Проверка границ карты
    if (new_x < min_x) new_x = min_x;
    if (new_x > max_x) new_x = max_x;
    if (new_y < min_y) new_y = min_y;
    if (new_y > max_y) new_y = max_y;
    
    x = new_x;
    y = new_y;
}


void NPC::save(std::ostream &os)
{
    os << (int)type_ << " " << x << " " << y << " " << name_ << "\n";
}

std::ostream &operator<<(std::ostream &os, const NPC &npc) {
    os << "{type=" << static_cast<int>(npc.type_)
       << ", x=" << npc.x
       << ", y=" << npc.y
       << ", name=" << npc.name_
       << ", status=" << (npc.dead ? "dead" : "alive") << "}";
    return os;
}