#include "display.hpp"

#include <iostream>

void clear_screen(Memory& mem) {
    for (std::size_t addr = VRAM_LO; addr < VRAM_HI; ++addr) {
        mem_set(mem, addr, 0);
    }
}

void plot(Memory& mem, int x, int y) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return;
    }
    const std::size_t addr = VRAM_LO + static_cast<std::size_t>(y * 8 + x / 8);
    const Byte bit = static_cast<Byte>(7 - (x % 8));
    mem.data[addr] |= static_cast<Byte>(1u << bit);
}

void unplot(Memory& mem, int x, int y) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return;
    }
    const std::size_t addr = VRAM_LO + static_cast<std::size_t>(y * 8 + x / 8);
    const Byte bit = static_cast<Byte>(7 - (x % 8));
    mem.data[addr] &= static_cast<Byte>(~(1u << bit));
}

void show(const Memory& mem) {
    for (int y = 0; y < SCREEN_HEIGHT; ++y) {
        for (int x = 0; x < SCREEN_WIDTH; ++x) {
            const std::size_t addr = VRAM_LO + static_cast<std::size_t>(y * 8 + x / 8);
            const Byte bit = static_cast<Byte>(7 - (x % 8));
            const bool lit = ((mem.data[addr] >> bit) & 1u) != 0;
            std::cout << (lit ? '#' : '.');
        }
        std::cout << '\n';
    }
}
