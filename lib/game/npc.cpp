#include "npc.hpp"

namespace game {

std::string GetNpcType(NPCVariant& npc_variant) {
    std::string npc_type;
    std::visit(overloaded{
                   [&npc_type](const Squirrel&) { npc_type = "Squirrel"; },
                   [&npc_type](const Werewolf&) { npc_type = "Werewolf"; },
                   [&npc_type](const Druid&) { npc_type = "Druid"; },
               },
               npc_variant);
    return npc_type;
}

} // namespace game
