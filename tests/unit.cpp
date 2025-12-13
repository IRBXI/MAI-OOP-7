#include <gtest/gtest.h>
#include <ranges>
#include <tuple>

#include "coroutine.hpp"
#include "logger.hpp"
#include "map.hpp"
#include "npc.hpp"
#include "npc_factory.hpp"

namespace game {

namespace {

TEST(FactoryTest, Creation) {
    auto npc1 = NPCFactory::CreateNPC(NPCEnum::SQUIRREL, "Andrew", {1, 1});
    auto npc2 = NPCFactory::CreateNPC(NPCEnum::WEREWOLF, "Timur", {1, 1});
    auto npc3 = NPCFactory::CreateNPC(NPCEnum::DRUID, "Kirill", {1, 1});

    std::string name;
    Coordinates pos;

    std::visit(
        [&name, &pos](const auto& npc) {
            name = npc.Name();
            pos = npc.Coords();
        },
        npc1);
    EXPECT_EQ(name, "Andrew");
    EXPECT_EQ(pos.x, 1);
    EXPECT_EQ(pos.y, 1);
    std::visit(
        [&name, &pos](const auto& npc) {
            name = npc.Name();
            pos = npc.Coords();
        },
        npc2);
    EXPECT_EQ(name, "Timur");
    EXPECT_EQ(pos.x, 1);
    EXPECT_EQ(pos.y, 1);
    std::visit(
        [&name, &pos](const auto& npc) {
            name = npc.Name();
            pos = npc.Coords();
        },
        npc3);
    EXPECT_EQ(name, "Kirill");
    EXPECT_EQ(pos.x, 1);
    EXPECT_EQ(pos.y, 1);
}

// Helper for std::visit
template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

TEST(CoroutineTest, Walking) {
    Map map = CreateMap();
    map[1][1] = Druid("Kirill", {1, 1});

    WalkFuture walk_future = WalkingCoroutine(map, 1, 1, {true, 0});
    walk_future.MoveNext();
    Coordinates new_coords = walk_future.NewCoords();

    // The Druid should've moved away from this tile
    EXPECT_EQ(map[1][1].index(), 0);

    // The Druid should stand on the new coords
    EXPECT_EQ(map[new_coords.x][new_coords.y].index(), 3);

    Coordinates druid_coords;
    std::visit(overloaded{[](const auto&) {},
                          [&druid_coords](const Druid& druid) {
                              druid_coords = druid.Coords();
                          }},
               map[new_coords.x][new_coords.y]);

    // Druids coords should've also been updated
    EXPECT_EQ(druid_coords, new_coords);
}

TEST(FightTest, WerewolfKillTest) {
    Map map = CreateMap();
    map[3][3] = Squirrel("Andrew", {3, 3});
    map[1][1] = Werewolf("Timur", {1, 1});
    map[2][2] = Druid("Kirill", {2, 2});
    ConsoleLogger logger;
    Dice dice({true, 1000});
    std::tuple<ConsoleLogger&> loggers(logger);
    Fighter<ConsoleLogger> fighter(map, dice, loggers);

    fighter.RunFightCycle();

    int druid_count = 0;
    for (const auto& map_tile : std::views::join(map)) {
        // Timur should've killed Kirill
        std::visit(
            overloaded{[](const auto&) {},
                       [&druid_count](const Druid& druid) { druid_count++; }},
            map_tile);
    }
    EXPECT_EQ(druid_count, 0);
}

TEST(FightTest, DruidDefenseTest) {
    Map map = CreateMap();
    map[3][3] = Squirrel("Andrew", {3, 3});
    map[1][1] = Werewolf("Timur", {1, 1});
    map[2][2] = Druid("Kirill", {2, 2});
    ConsoleLogger logger;
    // With a 0 seed the druid lives because he defends
    Dice dice({true, 0});
    std::tuple<ConsoleLogger&> loggers(logger);
    Fighter<ConsoleLogger> fighter(map, dice, loggers);

    // Timur should kill Kirill
    fighter.RunFightCycle();

    int druid_count = 0;
    for (const auto& map_tile : std::views::join(map)) {
        std::visit(
            overloaded{[](const auto&) {},
                       [&druid_count](const Druid& druid) { druid_count++; }},
            map_tile);
    }
    EXPECT_NE(druid_count, 0);
}

TEST(FightTest, SquirrelKillTest) {
    Map map = CreateMap();
    map[3][3] = Squirrel("Timur", {3, 3});
    map[1][1] = Druid("Grigoriy", {1, 1});
    map[2][2] = Druid("Kirill", {2, 2});
    ConsoleLogger logger;
    Dice dice({true, 50});
    std::tuple<ConsoleLogger&> loggers(logger);
    Fighter<ConsoleLogger> fighter(map, dice, loggers);

    // Timur should kill Kirill and Grigoriy
    fighter.RunFightCycle();

    int druid_count = 0;
    for (const auto& map_tile : std::views::join(map)) {
        std::visit(
            overloaded{[](const auto&) {},
                       [&druid_count](const Druid& druid) { druid_count++; }},
            map_tile);
    }

    EXPECT_EQ(druid_count, 0);
}

TEST(FightTest, DruidKillTest) {
    Map map = CreateMap();
    map[3][3] = Druid("Timur", {3, 3});
    map[1][1] = Druid("Grigoriy", {1, 1});
    map[2][2] = Druid("Kirill", {2, 2});
    ConsoleLogger logger;
    Dice dice({true, 0});
    std::tuple<ConsoleLogger&> loggers(logger);
    Fighter<ConsoleLogger> fighter(map, dice, loggers);

    // Everyone should live since druids don't fight
    fighter.RunFightCycle();

    int npc_count = 0;
    for (const auto& map_tile : std::views::join(map)) {
        std::visit(overloaded{[](std::monostate) {},
                              [&npc_count](const auto& npc) { npc_count++; }},
                   map_tile);
    }

    EXPECT_EQ(npc_count, 3);
}

} // namespace

} // namespace game
