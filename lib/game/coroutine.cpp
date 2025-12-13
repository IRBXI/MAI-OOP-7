#include "coroutine.hpp"

#include <algorithm>
#include <cassert>
#include <variant>

#include "map.hpp"
#include "random.hpp"

namespace game {

WalkFuture WalkFuture::promise_type::get_return_object() {
    return WalkFuture{std::coroutine_handle<promise_type>::from_promise(*this)};
}

std::suspend_always WalkFuture::promise_type::initial_suspend() { return {}; }

std::suspend_always WalkFuture::promise_type::final_suspend() noexcept {
    return {};
}

void WalkFuture::promise_type::return_void() {}

std::suspend_always WalkFuture::promise_type::yield_value(Coordinates coords) {
    current_coords = coords;
    return {};
}

void WalkFuture::promise_type::unhandled_exception() { std::terminate(); }

WalkFuture::WalkFuture(std::coroutine_handle<promise_type> c) : coro(c) {}

WalkFuture::WalkFuture(WalkFuture&& other) noexcept : coro(other.coro) {
    other.coro = nullptr;
}

WalkFuture::~WalkFuture() {
    if (coro)
        coro.destroy();
}

bool WalkFuture::MoveNext() {
    coro.resume();
    return !coro.done();
}

const Coordinates& WalkFuture::NewCoords() {
    return coro.promise().current_coords;
}

namespace {

enum class Direction {
    LEFT,
    RIGHT,
    DOWN,
    UP,
};

// Helper for std::visit
template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

} // namespace

WalkFuture WalkingCoroutine(Map& map, int previous_x, int previous_y,
                            std::pair<bool, int> with_seed) {
    int max_walk_dist;
    std::visit(overloaded{[](std::monostate) {
                              assert(
                                  "A walking coroutine should be called only "
                                  "with coordinates on which an npc stands");
                          },
                          [&max_walk_dist](const auto& npc) {
                              max_walk_dist = npc.MAX_WALK_DIST;
                          }},
               map[previous_x][previous_y]);
    RandomUniformInt direction_generator(0, 3);
    RandomUniformInt walk_dist_generator(0, max_walk_dist);
    int current_x = previous_x, current_y = previous_y;
    // while the npc is alive
    while (map[current_x][current_y].index() != 0) {
        previous_x = current_x;
        previous_y = current_y;
        // Rerolling the move until the npcs goes on the empty tile
        do {
            switch (static_cast<Direction>(direction_generator())) {
            case Direction::LEFT:
                current_x = std::max(current_x - walk_dist_generator(), 0);
                break;
            case Direction::RIGHT:
                current_x = std::min(current_x + walk_dist_generator(),
                                     static_cast<int>(MAP_SIZE) - 1);
                break;
            case Direction::DOWN:
                current_y = std::min(current_y + walk_dist_generator(),
                                     static_cast<int>(MAP_SIZE) - 1);
                break;
            case Direction::UP:
                current_y = std::max(current_y - walk_dist_generator(), 0);
                break;
            }
        } while (map[current_x][current_y].index() != 0);
        // Actually moving the npc
        map[current_x][current_y] = map[previous_x][previous_y];
        map[previous_x][previous_y] = std::monostate();
        std::visit(overloaded{
                       [](std::monostate) { assert(false && "IMPOSSIBLE"); },
                       [current_x, current_y](auto& npc) {
                           Coordinates& coords = npc.Coords();
                           coords.x = current_x;
                           coords.y = current_y;
                       },
                   },
                   map[current_x][current_y]);
        co_yield {current_x, current_y};
    }
}

} // namespace game
