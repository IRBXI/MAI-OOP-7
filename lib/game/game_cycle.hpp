#pragma once

#include <semaphore>

#include "fighter.hpp"
#include "logger.hpp"
#include "map.hpp"

namespace game {

template <Logger... Loggers>
void GameCycle(Fighter<Loggers...>& fighter, Map& map,
               std::binary_semaphore& print_sem,
               std::binary_semaphore& walk_sem, std::size_t ITERATION_COUNT);

}

#include "game_cycle.ipp"
