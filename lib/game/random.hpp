#pragma once

#include <random>

#include "npc.hpp"

namespace game {

class RandomUniformInt {
private:
    std::random_device rd_;
    std::mt19937 gen_;
    std::uniform_int_distribution<> distrib_;

public:
    RandomUniformInt(int start, int end,
                     std::pair<bool, int> with_seed = {false, 0}) noexcept;

    int operator()() noexcept;
};

class Dice {
private:
    RandomUniformInt distrib_;

public:
    Dice(std::pair<bool, int> with_seed = {false, 0}) noexcept;

    int Roll() noexcept;
};

NPCVariant GetRandomNPC() noexcept;

} // namespace game
