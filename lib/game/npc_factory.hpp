#pragma once

#include <variant>

#include "npc.hpp"

namespace game {

using NPCVariant = std::variant<Squirrel, Werewolf, Druid>;

class NPCFactory {
public:
    static NPCVariant CreateNPC(NPCEnum npc, std::string name,
                                Coordinates coords);
    static NPCVariant CreateNPCFromStdIn();
    static NPCVariant LoadNPCFromFile(std::string_view file_name);
    static void LoadNPCToFile(NPCVariant& npc_variant,
                              std::string_view file_name);
};

}; // namespace game
