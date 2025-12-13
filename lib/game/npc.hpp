#pragma once

#include <concepts>
#include <string>
#include <variant>

#include "coordinates.hpp"
#include "logger.hpp"

namespace game {

// forward declarations
template <game::Logger... _>
class Fighter;

template <typename T>
concept NPC = requires(T npc, const T const_npc) {
    { npc.Coords() } noexcept -> std::same_as<Coordinates&>;
    { const_npc.Coords() } noexcept -> std::same_as<const Coordinates&>;
    { npc.Name() } noexcept -> std::same_as<std::string>;
    { npc.MAX_WALK_DIST } noexcept -> std::same_as<int>;
    { npc.MAX_KILL_DIST } noexcept -> std::same_as<int>;
};

template <typename T>
class NPCBase {
protected:
    std::string name_;
    Coordinates coords_;

public:
    NPCBase(const std::string& name, Coordinates coords);

    const Coordinates& Coords() const noexcept;
    Coordinates& Coords() noexcept;

    std::string Name() const noexcept;

    template <Logger... Loggers>
    void Accept(Fighter<Loggers...>& fighter) const noexcept;
};

class Squirrel : public NPCBase<Squirrel> {
public:
    using NPCBase<Squirrel>::NPCBase;

    static constexpr int MAX_WALK_DIST = 5;
    static constexpr int MAX_KILL_DIST = 5;
};

class Werewolf : public NPCBase<Werewolf> {
public:
    using NPCBase<Werewolf>::NPCBase;

    static constexpr int MAX_WALK_DIST = 40;
    static constexpr int MAX_KILL_DIST = 5;
};

class Druid : public NPCBase<Druid> {
public:
    using NPCBase<Druid>::NPCBase;

    static constexpr int MAX_WALK_DIST = 10;
    static constexpr int MAX_KILL_DIST = 10;
};

enum class NPCEnum {
    SQUIRREL,
    WEREWOLF,
    DRUID,
};

using NPCVariant = std::variant<Squirrel, Werewolf, Druid>;

std::string GetNpcType(NPCVariant& npc_variant);

}; // namespace game

#include "npc.ipp"
