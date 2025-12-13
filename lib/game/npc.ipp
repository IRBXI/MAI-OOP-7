#pragma once
#include "npc.hpp"

#include "coordinates.hpp"
#include "fighter.hpp"
#include "logger.hpp"

namespace game {

template <typename _>
NPCBase<_>::NPCBase(const std::string& name, Coordinates coords)
    : name_(name), coords_(coords){};

template <typename _>
const Coordinates& NPCBase<_>::Coords() const noexcept {
    return coords_;
}

template <typename _>
Coordinates& NPCBase<_>::Coords() noexcept {
    return coords_;
}

template <typename _>
std::string NPCBase<_>::Name() const noexcept {
    return name_;
}

template <typename T>
template <Logger... Loggers>
void NPCBase<T>::Accept(Fighter<Loggers...>& fighter) const noexcept {
    fighter.Fight(*static_cast<const T*>(this));
}

} // namespace game
