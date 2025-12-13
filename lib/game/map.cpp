#include "map.hpp"

#include <variant>

#include "npc.hpp"

namespace game {

Map CreateMap() {
    return std::vector<std::vector<MapTile>>(
        MAP_SIZE, std::vector<MapTile>(MAP_SIZE, std::monostate()));
}

namespace {

// Helper for std::visit
template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

} // namespace

char ConvertMapTileToChar(MapTile& tile) noexcept {
    char res;
    std::visit(overloaded{
                   [&res](std::monostate) { res = ' '; },
                   [&res](const Squirrel&) { res = 'S'; },
                   [&res](const Werewolf&) { res = 'W'; },
                   [&res](const Druid&) { res = 'D'; },
               },
               tile);
    return res;
}

} // namespace game
