#pragma once

#include "memory.hpp"

constexpr std::size_t VRAM_LO = 0xA00;
constexpr std::size_t VRAM_HI = 0xB00;
constexpr int SCREEN_WIDTH = 64;
constexpr int SCREEN_HEIGHT = 32;

void clear_screen(Memory& mem);
void plot(Memory& mem, int x, int y);
void unplot(Memory& mem, int x, int y);
void show(const Memory& mem);
