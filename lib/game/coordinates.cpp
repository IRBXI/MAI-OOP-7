#include "coordinates.hpp"

#include <cstdlib>

namespace game {

int Coordinates::Dist(Coordinates a, Coordinates b) {
    return std::abs(a.x - b.x) + std::abs(a.y - b.y);
};

} // namespace game
