#include <cmath>

inline void save(const set_t& npcs, const std::string& filename)
{
    std::ofstream os(filename);
    if (!os.is_open()) {
        std::cerr << "Cannot open file " << filename << "\n";
        return;
    }

    os << npcs.size() << "\n";
    for (auto &npc : npcs)
        npc->save(os);
}

set_t load(const std::string& file)
{
    set_t result;
    std::ifstream is(file);
    if (!is.good()) return result;

    int count;
    is >> count;

    for (int i = 0; i < count; i++)
    {
        auto npc = factory(is);
        if (npc)
            result.push_back(npc);
    }

    return result;
}


std::ostream &operator<<(std::ostream &os, const set_t &array)
{
    for (auto &n : array)
        n->print();
    return os;
}



set_t fight(set_t& current, int distance) {
    for (size_t i = 0; i < current.size(); ++i) {
        if (current[i]->isDead()) continue;

        for (size_t j = 0; j < current.size(); ++j) {
            if (i == j || current[j]->isDead()) continue;
            if (!current[i]->is_close(current[j], distance)) continue;
            if (current[i]->isDead()) break; // attacker died earlier in this round

            auto attacker = current[i];
            auto defender = current[j];

            AttackVisitor visitor(attacker);
            defender->accept(visitor); // attack via visitor
        }
    }

    set_t survivors;
    survivors.reserve(current.size());
    for (auto &npc : current) {
        if (!npc->isDead())
            survivors.push_back(npc);
    }
    return survivors;
}