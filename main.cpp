#include <functional>
#include <semaphore>
#include <thread>
#include <tuple>

#include "fighter.hpp"
#include "game_cycle.hpp"
#include "logger.hpp"
#include "map.hpp"
#include "npc.hpp"
#include "random.hpp"

namespace {

using NPCVariant = std::variant<game::Squirrel, game::Werewolf, game::Druid>;

}

static constexpr std::size_t NPC_COUNT = 50;
static constexpr std::size_t ITERATION_COUNT = 30;

int main() {
    game::Map map = game::CreateMap();
    // Filling the map with random npcs
    for (std::size_t i = 0; i < NPC_COUNT; ++i) {
        NPCVariant npc_variant = game::GetRandomNPC();
        std::visit(
            [&map](const auto& npc) {
                auto [x, y] = npc.Coords();
                map[x][y] = npc;
            },
            npc_variant);
    }
    game::ConsoleLogger console_logger;
    game::FileLogger file_logger("log.txt");
    std::tuple<game::ConsoleLogger&, game::FileLogger&> loggers(console_logger,
                                                                file_logger);
    game::Dice dice;
    game::Fighter<game::ConsoleLogger, game::FileLogger> fighter(map, dice,
                                                                 loggers);

    std::binary_semaphore print_sem(0), walk_sem(1);
    std::thread game_cycle_thread(
        game::GameCycle<game::ConsoleLogger, game::FileLogger>,
        std::ref(fighter), std::ref(map), std::ref(print_sem),
        std::ref(walk_sem), ITERATION_COUNT);
    game_cycle_thread.detach();

    for (std::size_t i = 0; i < ITERATION_COUNT + 1; ++i) {
        // Wait for the game cycle thread to finish the cycle
        walk_sem.acquire();

        game::LogMap<game::ConsoleLogger, game::FileLogger>(map, loggers);

        {
            using namespace std::chrono_literals;
            std::this_thread::sleep_for(1s);
        }

        print_sem.release();
    }
}
