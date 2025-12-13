#pragma once

#include "game_cycle.hpp"

#include <semaphore>

#include "coroutine.hpp"

namespace game {

template <Logger... Loggers>
void GameCycle(Fighter<Loggers...>& fighter, Map& map,
               std::binary_semaphore& print_sem,
               std::binary_semaphore& walk_sem, std::size_t ITERATION_COUNT) {
    std::vector<WalkFuture> walk_futures;
    std::vector<bool> is_alive;
    for (std::size_t i = 0; i < MAP_SIZE; ++i) {
        for (std::size_t j = 0; j < MAP_SIZE; ++j) {
            if (map[i][j].index() != 0) {
                walk_futures.push_back(WalkingCoroutine(map, i, j));
            }
        }
    }
    is_alive.resize(walk_futures.size(), true);

    for (std::size_t i = 0; i < ITERATION_COUNT; ++i) {
        // wait for map to print
        print_sem.acquire();

        // Moving everyone
        for (std::size_t j = 0; j < walk_futures.size(); ++j) {
            if (!is_alive[j]) {
                continue;
            }
            is_alive[j] = walk_futures[j].MoveNext();
        }

        // Fighting everyone with everyone
        fighter.RunFightCycle();

        // after walking and fighting notify the main thread so it logs the map
        walk_sem.release();
    }
}

} // namespace game
