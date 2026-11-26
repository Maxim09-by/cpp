#pragma once

#include <cstdint>

#include "memory.hpp"

constexpr std::uint16_t STACK_LO = 0xF00;
constexpr std::uint16_t STACK_HI = 0xFFF;

struct Stack {
    Memory* mem = nullptr;
    std::uint16_t sp = STACK_HI;
};

bool stack_push_byte(Stack& stack, Byte value);
bool stack_pop_byte(Stack& stack, Byte& out);
bool stack_push_word(Stack& stack, std::uint16_t value);
bool stack_pop_word(Stack& stack, std::uint16_t& out);
