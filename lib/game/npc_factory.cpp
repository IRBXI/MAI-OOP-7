#include "npc_factory.hpp"

#include <fstream>
#include <iostream>
#include <map>

namespace game {

NPCVariant NPCFactory::CreateNPC(NPCEnum npc, std::string name,
                                 Coordinates coords) {
    switch (npc) {
    case NPCEnum::SQUIRREL:
        return Squirrel(name, coords);
        break;
    case NPCEnum::WEREWOLF:
        return Werewolf(name, coords);
        break;
    case NPCEnum::DRUID:
        return Druid(name, coords);
        break;
    }
    // Actually unreachable
    // Could use std::unreachable() if we used c++23
    return Squirrel(name, coords);
}

namespace {

static std::map<std::string, NPCEnum> to_enum{{"Squirrel", NPCEnum::SQUIRREL},
                                              {"Werewolf", NPCEnum::WEREWOLF},
                                              {"Druid", NPCEnum::DRUID}};
}

NPCVariant NPCFactory::CreateNPCFromStdIn() {
    std::string npc_type;
    std::string name;
    int x, y;
    std::cin >> npc_type >> name >> x >> y;
    return CreateNPC(to_enum[npc_type], name, {x, y});
}

NPCVariant NPCFactory::LoadNPCFromFile(std::string_view file_name) {
    std::string npc_type;
    std::string name;
    int x, y;
    std::ifstream ifile_stream(file_name.data());
    ifile_stream >> npc_type >> name >> x >> y;
    return CreateNPC(to_enum[npc_type], name, {x, y});
}

void NPCFactory::LoadNPCToFile(NPCVariant& npc_variant,
                               std::string_view file_name) {
    std::string npc_type, name;
    int x, y;
    npc_type = GetNpcType(npc_variant);
    std::visit(
        [&x, &y, &name](const auto& npc) {
            Coordinates coords = npc.Coords();
            x = coords.x;
            y = coords.y;
            name = npc.Name();
        },
        npc_variant);
    std::ofstream ifile_stream(file_name.data());
    ifile_stream << npc_type << name << x << y;
}

}; // namespace game
