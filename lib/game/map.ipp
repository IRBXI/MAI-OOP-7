#pragma once

#include "map.hpp"

#include <tuple>

namespace game {

template <Logger... Loggers>
void LogMap(Map& map, std::tuple<Loggers&...> loggers) {
    std::string map_string;
    for (std::size_t i = 0; i < MAP_SIZE; ++i) {
        for (std::size_t j = 0; j < MAP_SIZE; ++j) {
            map_string.push_back('[');
            map_string.push_back(ConvertMapTileToChar(map[i][j]));
            map_string.push_back(']');
        }
        map_string.push_back('\n');
    }
    std::apply(
        [&map_string](auto&... loggers) { (loggers.Log(map_string), ...); },
        loggers);
}

} // namespace game
