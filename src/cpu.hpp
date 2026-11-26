#pragma once

#include <cstdint>

#include "memory.hpp"
#include "stack.hpp"

enum class Op : std::uint8_t {
    Halt = 0x00,
    Nop = 0x01,
    Out = 0x02,
    OutN = 0x03,
    OutS = 0x04,

    Add = 0x10,
    Sub = 0x11,
    And = 0x12,
    Or = 0x13,
    Xor = 0x14,
    Not = 0x15,
    Shl = 0x16,
    Shr = 0x17,
    Inc = 0x18,
    Dec = 0x19,
    Cmp = 0x1A,
    Mul = 0x1B,

    LoadI_A = 0x20,
    LoadI_B = 0x21,
    LoadA = 0x22,
    LoadB = 0x23,
    StoreA = 0x24,
    StoreB = 0x25,
    MovAB = 0x26,
    MovBA = 0x27,
    LoadH = 0x28,
    LoadAH = 0x29,
    StoreAH = 0x2A,
    IncH = 0x2B,
    DecH = 0x2C,
    HLow = 0x2D,

    Jump = 0x30,
    JumpZ = 0x31,
    JumpNZ = 0x32,

    Cls = 0x40,
    Plot = 0x41,
    Unplot = 0x42,
    Show = 0x43,

    PushA = 0x50,
    PopA = 0x51,
    PushB = 0x52,
    PopB = 0x53,
    Call = 0x54,
    Ret = 0x55,
};

struct Flags {
    bool z = false;
    bool n = false;
    bool c = false;
};

struct CPU {
    Memory* mem = nullptr;
    Stack stack;
    std::uint16_t pc = 0;
    Byte a = 0;
    Byte b = 0;
    std::uint16_t h = 0;
    Flags f{};
    bool halted = false;
};

std::uint8_t decode_group(Byte op);
std::uint8_t decode_subcode(Byte op);

void step(CPU& cpu);
void dump_regs(const CPU& cpu);
