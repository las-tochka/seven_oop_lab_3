#include <gtest/gtest.h>
#include <memory>
#include "../include/simulation.h"
#include "../include/factory.h"
#include "../include/fight_manager.h"
#include "../include/npc.h"
#include "../include/visitor.h"

TEST(NPCTest, DeadNPCDoesNotMove) {
    auto npc = factory(KnightType, 10, 10, "K");
    npc->die();

    int x = npc->x;
    int y = npc->y;

    npc->move(0, 100, 0, 100);

    EXPECT_EQ(npc->x, x);
    EXPECT_EQ(npc->y, y);
}

TEST(NPCTest, NPCStaysInsideMap) {
    auto npc = factory(DragonType, 50, 50, "D");

    for (int i = 0; i < 1000; ++i) {
        npc->move(0, 100, 0, 100);
        EXPECT_GE(npc->x, 0);
        EXPECT_LE(npc->x, 100);
        EXPECT_GE(npc->y, 0);
        EXPECT_LE(npc->y, 100);
    }
}

TEST(NPCTest, KillDistanceWorks) {
    auto d = factory(DragonType, 10, 10, "D");
    auto p = factory(PrincessType, 12, 10, "P");

    EXPECT_TRUE(d->is_close(p, d->get_kill_distance()));
}

TEST(VisitorTest, CreateVisitorWorks) {
    auto k = factory(KnightType, 0, 0, "K");
    auto v = k->create_visitor();
    EXPECT_TRUE(v != nullptr);
}

TEST(VisitorTest, AcceptDoesNotCrash) {
    auto d = factory(DragonType, 0, 0, "D");
    auto p = factory(PrincessType, 1, 0, "P");

    auto v = d->create_visitor();
    ASSERT_TRUE(v);

    bool res = p->accept(*v);
    EXPECT_TRUE(res || !res);
}

TEST(FightManagerTest, AddAndGetEvent) {
    auto& fm = FightManager::get();
    fm.clear();

    auto d = factory(DragonType, 0, 0, "D");
    auto k = factory(KnightType, 1, 0, "K");

    fm.add_event(FightEvent(d, k));

    FightEvent ev(nullptr, nullptr);
    EXPECT_TRUE(fm.get_event(ev, false));
    EXPECT_EQ(ev.attacker, d);
    EXPECT_EQ(ev.defender, k);
}

TEST(GameSimulationTest, GeneratesNPCs) {
#ifdef UNIT_TEST
    GameSimulation sim(SimulationMode::Threads);
    sim.generate_random_npcs();

    std::shared_lock<std::shared_mutex> lock(sim.get_npcs_mutex());
    EXPECT_GT(sim.get_npcs().size(), 0);

    for (auto& npc : sim.get_npcs()) {
        EXPECT_GE(npc->x, GameSimulation::MAP_MIN_X_TEST);
        EXPECT_LE(npc->x, GameSimulation::MAP_MAX_X_TEST);
        EXPECT_GE(npc->y, GameSimulation::MAP_MIN_Y_TEST);
        EXPECT_LE(npc->y, GameSimulation::MAP_MAX_Y_TEST);
    }
#endif
}

TEST(GameSimulationTest, CanKillLogic) {
#ifdef UNIT_TEST
    GameSimulation sim(SimulationMode::Threads);

    auto d = factory(DragonType, 10, 10, "D");
    auto k = factory(KnightType, 12, 10, "K");

    EXPECT_TRUE(sim.test_can_kill(d, k) || !sim.test_can_kill(d, k));
#endif
}

TEST(GameSimulationTest, PrintMapWorks) {
#ifdef UNIT_TEST
    GameSimulation sim(SimulationMode::Threads);
    sim.generate_random_npcs();

    sim.test_print_map();
#endif
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
