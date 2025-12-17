#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_set>

#include "dragon.h"
#include "factory.h"
#include "functions.h"
#include "knight.h"
#include "npc.h"
#include "princess.h"
#include "visitor.h"

namespace {
constexpr int MIN_COORD = 0;
constexpr int MAX_COORD = 500;

bool coords_valid(int x, int y) {
    return x >= MIN_COORD && x <= MAX_COORD && y >= MIN_COORD && y <= MAX_COORD;
}

void rebuild_name_set(const set_t& npcs, std::unordered_set<std::string>& names) {
    names.clear();
    for (auto& npc : npcs) names.insert(npc->name());
}

void print_menu() {
    std::cout << "\n--- Dungeon Editor ---\n"
              << "1) Add NPC\n"
              << "2) Save to file\n"
              << "3) Load from file\n"
              << "4) List NPCs\n"
              << "5) Fight (set distance)\n"
              << "0) Exit\n"
              << "Choose: ";
}

int read_int() {
    int v;
    while (!(std::cin >> v)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid number, try again: ";
    }
    return v;
}

void add_npc(set_t& npcs, std::unordered_set<std::string>& names) {
    std::cout << "Choose type (1-Dragon, 2-Knight, 3-Princess): ";
    int t = read_int();
    if (t < 1 || t > 3) {
        std::cout << "Unknown type\n";
        return;
    }
    std::cout << "Enter x y (0..500): ";
    int x = read_int();
    int y = read_int();
    if (!coords_valid(x, y)) {
        std::cout << "Coords out of bounds\n";
        return;
    }
    std::cout << "Enter unique name: ";
    std::string name;
    std::cin >> name;
    if (names.count(name)) {
        std::cout << "Name already exists\n";
        return;
    }

    auto npc = factory(static_cast<NpcType>(t), x, y, name);
    if (!npc) {
        std::cout << "Failed to create NPC\n";
        return;
    }
    npcs.push_back(npc);
    names.insert(name);
    std::cout << "NPC added\n";
}

void list_npcs(const set_t& npcs) {
    if (npcs.empty()) {
        std::cout << "No NPCs\n";
        return;
    }
    for (auto& n : npcs) n->print();
}

void save_npcs(const set_t& npcs) {
    std::cout << "Filename to save: ";
    std::string file;
    std::cin >> file;
    save(npcs, file);
    std::cout << "Saved\n";
}

void load_npcs(set_t& npcs, std::unordered_set<std::string>& names) {
    std::cout << "Filename to load: ";
    std::string file;
    std::cin >> file;
    auto loaded = load(file);
    size_t added = 0, skipped = 0;
    for (auto& npc : loaded) {
        if (!coords_valid(npc->x, npc->y) || names.count(npc->name())) {
            ++skipped;
            continue;
        }
        npcs.push_back(npc);
        names.insert(npc->name());
        ++added;
    }
    std::cout << "Loaded: " << added << ", skipped: " << skipped << "\n";
}

void fight_menu(set_t& npcs, std::unordered_set<std::string>& names) {
    if (npcs.size() < 2) {
        std::cout << "Not enough NPCs to fight\n";
        return;
    }
    std::cout << "Enter fight distance: ";
    int dist = read_int();
    size_t alive_before = 0;
    for (auto& npc : npcs) {
        if (!npc->isDead()) ++alive_before;
    }
    fight(npcs, dist);
    size_t alive_after = 0;
    for (auto& npc : npcs) {
        if (!npc->isDead()) ++alive_after;
    }
    std::cout << "Killed: " << (alive_before - alive_after) << ", survivors: " << alive_after << "\n";
}
} // namespace

int main() {
    set_t npcs;
    std::unordered_set<std::string> names;

    bool running = true;
    while (running) {
        print_menu();
        int choice = read_int();
        switch (choice) {
            case 1: add_npc(npcs, names); break;
            case 2: save_npcs(npcs); break;
            case 3: load_npcs(npcs, names); break;
            case 4: list_npcs(npcs); break;
            case 5: fight_menu(npcs, names); break;
            case 0: running = false; break;
            default: std::cout << "Unknown option\n"; break;
        }
    }

    std::cout << "Bye!\n";
    return 0;
}