#pragma once

#include <algorithm>
#include <cassert>
#include <format>
#include <ranges>
#include <tuple>
#include <variant>

#include "coordinates.hpp"
#include "map.hpp"
#include "npc.hpp"

namespace {

// Helper for std::visit
template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

} // namespace

namespace game {

template <Logger... Loggers>
Fighter<Loggers...>::Fighter(Map& map, Dice& dice,
                             std::tuple<Loggers&...>& loggers)
    : loggers_(loggers), dice_(dice), map_(map) {}

template <Logger... Loggers>
void Fighter<Loggers...>::Fight(const Squirrel& fighting_npc) noexcept {
    auto view_without_empty_tiles =
        std::views::join(map_) | std::views::filter([](const auto& map_tile) {
            return map_tile.index() != 0;
        });
    std::ranges::for_each(
        view_without_empty_tiles,
        [this, &fighting_npc](const auto& npc_variant) {
            std::visit(
                overloaded{
                    [](std::monostate) { assert(false && "IMPOSSIBLE SHIT"); },
                    [](const Squirrel&) {},
                    /* Werewolf or Druid*/
                    [this, &fighting_npc](const auto& npc) {
                        int attack_param = this->dice_.Roll();
                        int defense_param = this->dice_.Roll();
                        if (Coordinates::Dist(fighting_npc.Coords(),
                                              npc.Coords()) <=
                                fighting_npc.MAX_KILL_DIST and
                            attack_param > defense_param) {
                            this->killed_.insert(npc.Coords());
                        }
                    },
                },
                npc_variant);
        });
};

template <Logger... Loggers>
void Fighter<Loggers...>::Fight(const Werewolf& fighting_npc) noexcept {
    auto view_without_empty_tiles =
        std::views::join(map_) | std::views::filter([](const auto& map_tile) {
            return map_tile.index() != 0;
        });
    std::ranges::for_each(
        view_without_empty_tiles,
        [this, &fighting_npc](const auto& npc_variant) {
            std::visit(
                overloaded{
                    [](std::monostate) { assert(false && "IMPOSSIBLE"); },
                    [](const auto&) {},
                    [this, &fighting_npc](const Druid& npc) {
                        int attack_param = this->dice_.Roll();
                        int defense_param = this->dice_.Roll();
                        if (Coordinates::Dist(fighting_npc.Coords(),
                                              npc.Coords()) <=
                                fighting_npc.MAX_KILL_DIST and
                            attack_param > defense_param) {
                            auto [x, y] = npc.Coords();
                            this->killed_.insert(npc.Coords());
                        }
                    },
                },
                npc_variant);
        });
};

// Druid doesn't fight anyone
template <Logger... Loggers>
void Fighter<Loggers...>::Fight(const Druid& fighting_npc) noexcept {
    return;
};

template <Logger... Loggers>
void Fighter<Loggers...>::ApplyKilled() noexcept {
    std::ranges::for_each(killed_, [this](Coordinates killed_coords) {
        auto [x, y] = killed_coords;
        std::string name;
        std::visit(
            overloaded{[](std::monostate) { assert(false && "IMPOSSIBLE"); },
                       [&x, &y, &name](const auto& npc) { name = npc.Name(); }},
            this->map_[x][y]);
        std::apply(
            [&name, x, y](auto&... loggers) -> void {
                std::string message = std::format(
                    "Npc with name: {} died at coordinates: ({}, {})", name, x,
                    y);
                (loggers.Log(message), ...);
            },
            this->loggers_);
    });
    std::ranges::for_each(killed_, [this](Coordinates killed_coords) {
        auto [x, y] = killed_coords;
        map_[x][y] = std::monostate();
    });
    killed_.clear();
};

template <Logger... Loggers>
void Fighter<Loggers...>::RunFightCycle() noexcept {
    std::apply(
        [](auto&... loggers) { (loggers.Log("The fighting started"), ...); },
        loggers_);

    for (auto& row : map_) {
        for (auto& map_tile : row) {
            std::visit(overloaded{
                           [](std::monostate) {},
                           [this](const auto& npc) { npc.Accept(*this); },
                       },
                       map_tile);
        }
    }

    ApplyKilled();

    std::apply(
        [](auto&... loggers) { (loggers.Log("The fighting ended"), ...); },
        loggers_);
}

}; // namespace game
