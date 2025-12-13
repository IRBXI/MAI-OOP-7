#pragma once

#include <set>
#include <tuple>
#include <variant>

#include "coordinates.hpp"
#include "logger.hpp"
#include "map.hpp"
#include "npc.hpp"
#include "random.hpp"

namespace game {

// forward declarations
class Squirrel;
class Werewolf;
class Druid;
class Dice;

using NPCVariant = std::variant<Squirrel, Werewolf, Druid>;
using MapTile = std::variant<std::monostate, Squirrel, Werewolf, Druid>;
using Map = std::vector<std::vector<MapTile>>;

template <Logger... Loggers>
class Fighter {
private:
    std::tuple<Loggers&...>& loggers_;
    std::set<Coordinates> killed_;
    Dice& dice_;
    Map& map_;

public:
    Fighter(Map& map, Dice& dice, std::tuple<Loggers&...>& loggers);

    // fights for the current npc, adding all the killed npcs to killed_
    void Fight(const Squirrel& fighting_npc) noexcept;
    void Fight(const Werewolf& fighting_npc) noexcept;
    void Fight(const Druid& fighting_npc) noexcept;

    // applies the kills to the map
    // logs all the kills to the loggers
    void ApplyKilled() noexcept;

    // runs the entire fight cycle, calls Accept() on every npc and then calls
    // ApplyKilled()
    void RunFightCycle() noexcept;
};

}; // namespace game

#include "fighter.ipp"
