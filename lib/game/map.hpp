#pragma once

#include <variant>
#include <vector>

#include "logger.hpp"
#include "npc.hpp"

namespace game {

// forward declarations
class Squirrel;
class Werewolf;
class Druid;

static constexpr std::size_t MAP_SIZE = 10;

using MapTile = std::variant<std::monostate, Squirrel, Werewolf, Druid>;
using Map = std::vector<std::vector<MapTile>>;

Map CreateMap();

char ConvertMapTileToChar(MapTile& tile) noexcept;

template <Logger... Loggers>
void LogMap(Map& map, std::tuple<Loggers&...> loggers);

} // namespace game

#include "map.ipp"
