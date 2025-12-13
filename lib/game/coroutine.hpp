#pragma once

#include <coroutine>

#include "coordinates.hpp"
#include "map.hpp"

namespace game {

// using MapTile = std::variant<std::monostate, Squirrel, Werewolf, Druid>;
// using Map = std::vector<std::vector<MapTile>>;

struct WalkFuture {
    struct promise_type {
        Coordinates current_coords;
        WalkFuture get_return_object();
        std::suspend_always initial_suspend();
        std::suspend_always final_suspend() noexcept;
        void return_void();
        std::suspend_always yield_value(Coordinates coords);
        void unhandled_exception();
    };

    std::coroutine_handle<promise_type> coro;

    explicit WalkFuture(std::coroutine_handle<promise_type> c);
    WalkFuture(WalkFuture&& other) noexcept;
    WalkFuture(const WalkFuture&) = delete;
    WalkFuture& operator=(const WalkFuture&) = delete;
    ~WalkFuture();
    bool MoveNext();
    const Coordinates& NewCoords();
};

WalkFuture WalkingCoroutine(Map& map, int initial_x, int initial_y,
                            std::pair<bool, int> with_seed = {false, 0});

} // namespace game
