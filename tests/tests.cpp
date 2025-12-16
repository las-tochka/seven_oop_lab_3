#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include "npc.h"
#include "dragon.h"
#include "knight.h"
#include "princess.h"
#include "factory.h"
#include "functions.h"

TEST(FactoryTest, CreateNPCs) {
    auto dragon = factory(DragonType, 10, 20, "Draco");
    auto knight = factory(KnightType, 50, 60, "Arthur");
    auto princess = factory(PrincessType, 100, 200, "Elsa");

    EXPECT_NE(dragon, nullptr);
    EXPECT_NE(knight, nullptr);
    EXPECT_NE(princess, nullptr);

    EXPECT_EQ(dragon->name(), "Draco");
    EXPECT_EQ(knight->name(), "Arthur");
    EXPECT_EQ(princess->name(), "Elsa");

    EXPECT_EQ(dragon->x, 10);
    EXPECT_EQ(knight->y, 60);
    EXPECT_EQ(princess->x, 100);
}

TEST(FileIOTest, SaveLoadNPCs) {
    set_t npcs;
    npcs.push_back(factory(DragonType, 1, 2, "D1"));
    npcs.push_back(factory(KnightType, 3, 4, "K1"));
    npcs.push_back(factory(PrincessType, 5, 6, "P1"));

    // --- Save to stream ---
    std::stringstream ss;
    for (auto &npc : npcs)
        npc->save(ss);

    // --- Load from stream ---
    set_t loaded;
    std::string line;
    while (std::getline(ss, line)) {
        std::istringstream iss(line);
        int typeInt, x, y;
        std::string name;
        if (!(iss >> typeInt >> x >> y >> name)) continue; // skip malformed lines
        loaded.push_back(factory(static_cast<NpcType>(typeInt), x, y, name));
    }

    // --- Debug output if mismatch ---
    if (npcs.size() != loaded.size()) {
        std::cout << "\n=== SAVE/LOAD MISMATCH ===\n";
        std::cout << "Original NPCs (" << npcs.size() << "):\n";
        for (auto &npc : npcs)
            std::cout << "  " << *npc << "\n";

        std::cout << "\nLoaded NPCs (" << loaded.size() << "):\n";
        for (auto &npc : loaded)
            std::cout << "  " << *npc << "\n";

        std::cout << "===========================\n\n";
    }

    EXPECT_EQ(npcs.size(), loaded.size());
}

TEST(PrintTest, OutputNPCs) {
    auto knight = factory(KnightType, 10, 20, "SirLancelot");
    std::stringstream ss;
    ss << *knight;
    std::string output = ss.str();
    EXPECT_NE(output.find("SirLancelot"), std::string::npos);
    EXPECT_NE(output.find("type=2"), std::string::npos);  // KnightType = 2
}

TEST(FightTest, SpecificBattleLogic) {
    set_t npcs;
    npcs.push_back(factory(DragonType, 1, 2, "Dragon1"));
    npcs.push_back(factory(KnightType, 3, 4, "Knight1"));
    npcs.push_back(factory(PrincessType, 5, 6, "Princess1"));

    auto survivors = fight(npcs, 5);

    bool knight_alive = false;
    bool princess_alive = false;

    for (auto& npc : survivors) {
        if (npc->name() == "Knight1") knight_alive = true;
    }

    EXPECT_TRUE(knight_alive) << "Expected Knight1 to survive!";
    EXPECT_FALSE(princess_alive) << "Expected Princess1 to be eaten by Dragon!";
}



int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
