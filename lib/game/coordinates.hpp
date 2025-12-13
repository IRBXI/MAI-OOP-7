#pragma once

#include <compare>

namespace game {

struct Coordinates {
    int x, y;

    // uses Manhattan distance
    static int Dist(Coordinates a, Coordinates b);

    auto operator<=>(const Coordinates& other) const = default;
};

} // namespace game
