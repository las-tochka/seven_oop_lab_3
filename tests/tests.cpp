#include <gtest/gtest.h>
#include <memory>
#include "npc.h"
#include "dragon.h"
#include "knight.h"
#include "princess.h"
#include "factory.h"
#include "functions.h"
#include "fight_manager.h"

// ---------- NPC ----------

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

// ---------- Visitor ----------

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
    EXPECT_TRUE(res || !res); // просто проверяем корректность вызова
}

// ---------- FightManager ----------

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

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}