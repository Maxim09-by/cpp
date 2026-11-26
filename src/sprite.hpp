#pragma once

#include <cstddef>
#include <cstdint>

#include "memory.hpp"

struct Sprite {
    std::uint8_t x = 0;
    std::uint8_t y = 0;
    std::int8_t vx = 0;
    std::int8_t vy = 0;
    bool alive = false;
};

constexpr std::size_t SPRITE_COUNT = 8;

void tick_sprites(Sprite (&sprites)[SPRITE_COUNT]);
