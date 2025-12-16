#ifndef FACTORY_H
#define FACTORY_H

#include <memory>
#include <fstream>
#include <string>

#include "npc.h"
#include "dragon.h"
#include "knight.h"
#include "princess.h"

inline std::string npc_type_to_string(const std::shared_ptr<NPC>& npc) {
    switch (npc->type_) {
        case DragonType:   return "Dragon";
        case KnightType:   return "Knight";
        case PrincessType: return "Princess";
        default:           return "Unknown";
    }
}

class TextObserver : public IFightObserver {
public:
    static std::shared_ptr<TextObserver> instance() {
        static std::shared_ptr<TextObserver> inst(new TextObserver());
        return inst;
    }

    void on_fight(std::shared_ptr<NPC> a,
                  std::shared_ptr<NPC> d,
                  bool win) override
    {
        if (win) {
            std::cout << "[TEXT] "
                      << npc_type_to_string(a) << " " << a->name()
                      << " killed "
                      << npc_type_to_string(d) << " " << d->name()
                      << "\n";
        }
    }
};


class FileObserver : public IFightObserver {
private:
    std::ofstream file;

    FileObserver() {
        file.open("log.txt", std::ios::out | std::ios::trunc);
        if (!file.is_open()) {
            std::cerr << "ERROR: cannot open log file!\n";
        }
    }

public:
    static std::shared_ptr<FileObserver> instance() {
        static std::shared_ptr<FileObserver> inst(new FileObserver());
        return inst;
    }

    void on_fight(std::shared_ptr<NPC> attacker,
                  std::shared_ptr<NPC> defender,
                  bool win) override 
    {
        if (!file.is_open() || !win) return;

        file << npc_type_to_string(attacker) << " " << attacker->name()
             << " killed "
             << npc_type_to_string(defender) << " " << defender->name()
             << "\n";

        file.flush();  // << важная строчка!
    }
};



inline std::shared_ptr<NPC> factory(std::istream& is)
{
    int typeInt;
    int x, y;
    std::string name;

    if (!(is >> typeInt >> x >> y >> name))
        return nullptr;

    NpcType type = static_cast<NpcType>(typeInt);

    std::shared_ptr<NPC> npc;

    switch (type) {
        case DragonType:
            npc = std::make_shared<Dragon>(x, y, name);
            break;
        case KnightType:
            npc = std::make_shared<Knight>(x, y, name);
            break;
        case PrincessType:
            npc = std::make_shared<Princess>(x, y, name);
            break;
        default:
            return nullptr;
    }

    npc->subscribe(TextObserver::instance());
    npc->subscribe(FileObserver::instance());

    return npc;
}

inline std::shared_ptr<NPC> factory(NpcType type, int x, int y, const std::string& name)
{
    std::shared_ptr<NPC> npc;

    switch(type)
    {
        case DragonType:   npc = std::make_shared<Dragon>(x, y, name); break;
        case KnightType:   npc = std::make_shared<Knight>(x, y, name); break;
        case PrincessType: npc = std::make_shared<Princess>(x, y, name); break;
        default: return nullptr;
    }

    npc->subscribe(TextObserver::instance());
    npc->subscribe(FileObserver::instance());

    return npc;
}

#endif
