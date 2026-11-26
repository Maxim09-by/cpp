#include "cpu.hpp"

#include <iostream>

#include "alu.hpp"
#include "display.hpp"

std::uint8_t decode_group(Byte op) {
    return static_cast<std::uint8_t>((op >> 4) & 0x0Fu);
}

std::uint8_t decode_subcode(Byte op) {
    return static_cast<std::uint8_t>(op & 0x0Fu);
}

namespace {
void apply_alu_result(CPU& cpu, const AluResult& r) {
    cpu.a = r.value;
    cpu.f.z = r.z;
    cpu.f.n = r.n;
    cpu.f.c = r.c;
}

bool pc_read(const CPU& cpu, std::size_t offset, Byte& out) {
    if (cpu.pc + offset >= MEM_SIZE) {
        return false;
    }
    out = mem_get(*cpu.mem, static_cast<std::size_t>(cpu.pc) + offset);
    return true;
}

bool checked_h_load(CPU& cpu, Byte& value) {
    if (cpu.h >= MEM_SIZE) {
        std::cout << "H address outside memory: " << cpu.h << '\n';
        return false;
    }
    value = mem_get(*cpu.mem, cpu.h);
    return true;
}
}

void step(CPU& cpu) {
    cpu.stack.mem = cpu.mem;
    if (cpu.halted) {
        std::cout << "halted\n";
        return;
    }
    if (cpu.mem == nullptr) {
        std::cout << "cpu has no memory\n";
        return;
    }

    Byte op;
    if (!pc_read(cpu, 0, op)) {
        std::cout << "PC outside memory: " << cpu.pc << '\n';
        cpu.halted = true;
        return;
    }

    const Op instruction = static_cast<Op>(op);

    switch (instruction) {
    case Op::Halt:
    case Op::Nop:
    case Op::Out:
    case Op::OutN:
    case Op::OutS:
    case Op::Add:
    case Op::Sub:
    case Op::And:
    case Op::Or:
    case Op::Xor:
    case Op::Not:
    case Op::Shl:
    case Op::Shr:
    case Op::Inc:
    case Op::Dec:
    case Op::Cmp:
    case Op::Mul:
    case Op::LoadI_A:
    case Op::LoadI_B:
    case Op::LoadA:
    case Op::LoadB:
    case Op::StoreA:
    case Op::StoreB:
    case Op::MovAB:
    case Op::MovBA:
    case Op::LoadH:
    case Op::LoadAH:
    case Op::StoreAH:
    case Op::IncH:
    case Op::DecH:
    case Op::HLow:
    case Op::Jump:
    case Op::JumpZ:
    case Op::JumpNZ:
    case Op::Cls:
    case Op::Plot:
    case Op::Unplot:
    case Op::Show:
    case Op::PushA:
    case Op::PopA:
    case Op::PushB:
    case Op::PopB:
    case Op::Call:
    case Op::Ret:
        break;
    default:
        std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
        cpu.halted = true;
        return;
    }

    const std::uint8_t group = decode_group(op);
    const std::uint8_t subcode = decode_subcode(op);

    switch (group) {
    case 0x0:
        switch (subcode) {
        case 0x0:
            cpu.halted = true;
            break;
        case 0x1:
            break;
        case 0x2:
            std::cout << static_cast<char>(cpu.a);
            break;
        case 0x3:
            std::cout << static_cast<int>(cpu.a) << ' ';
            break;
        case 0x4: {
            Byte lo, hi;
            if (!pc_read(cpu, 1, lo) || !pc_read(cpu, 2, hi)) {
                std::cout << "PC outside memory\n";
                cpu.halted = true;
                break;
            }
            std::uint16_t addr = static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
            for (std::size_t count = 0; count < 256 && addr + count < MEM_SIZE; ++count) {
                Byte value = mem_get(*cpu.mem, addr + count);
                if (value == 0) break;
                std::cout << static_cast<char>(value);
            }
            cpu.pc += 3;
            break;
        }
        default:
            std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
            cpu.halted = true;
            break;
        }
        if (instruction != Op::OutS) cpu.pc += 1;
        break;

    case 0x1:
        switch (subcode) {
        case 0x0: apply_alu_result(cpu, alu_add(cpu.a, cpu.b)); break;
        case 0x1: apply_alu_result(cpu, alu_sub(cpu.a, cpu.b)); break;
        case 0x2: apply_alu_result(cpu, alu_and(cpu.a, cpu.b)); break;
        case 0x3: apply_alu_result(cpu, alu_or(cpu.a, cpu.b)); break;
        case 0x4: apply_alu_result(cpu, alu_xor(cpu.a, cpu.b)); break;
        case 0x5: apply_alu_result(cpu, alu_not(cpu.a)); break;
        case 0x6: apply_alu_result(cpu, alu_shl(cpu.a)); break;
        case 0x7: apply_alu_result(cpu, alu_shr(cpu.a)); break;
        case 0x8: apply_alu_result(cpu, alu_inc(cpu.a)); break;
        case 0x9: apply_alu_result(cpu, alu_dec(cpu.a)); break;
        case 0xA: {
            const AluResult r = alu_sub(cpu.a, cpu.b);
            cpu.f.z = r.z;
            cpu.f.n = r.n;
            cpu.f.c = r.c;
            break;
        }
        case 0xB:
            apply_alu_result(cpu, alu_mul(cpu.a, cpu.b));
            break;
        default:
            std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
            cpu.halted = true;
            break;
        }
        cpu.pc += 1;
        break;

    case 0x2:
        switch (subcode) {
        case 0x0: {
            Byte imm;
            if (!pc_read(cpu, 1, imm)) { std::cout << "PC outside memory\n"; return; }
            cpu.a = imm; cpu.pc += 2; break;
        }
        case 0x1: {
            Byte imm;
            if (!pc_read(cpu, 1, imm)) { std::cout << "PC outside memory\n"; return; }
            cpu.b = imm; cpu.pc += 2; break;
        }
        case 0x2:
        case 0x3:
        case 0x4:
        case 0x5:
        case 0x8: {
            Byte lo, hi;
            if (!pc_read(cpu, 1, lo) || !pc_read(cpu, 2, hi)) {
                std::cout << "PC outside memory\n"; return;
            }
            std::uint16_t addr = static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
            if (subcode == 0x8) {
                cpu.h = addr;
            } else if (subcode == 0x2 || subcode == 0x3) {
                if (addr >= MEM_SIZE) { std::cout << "address outside memory: " << addr << '\n'; return; }
                if (subcode == 0x2) cpu.a = mem_get(*cpu.mem, addr); else cpu.b = mem_get(*cpu.mem, addr);
            } else {
                if (addr >= MEM_SIZE) { std::cout << "address outside memory: " << addr << '\n'; return; }
                if (subcode == 0x4) mem_set(*cpu.mem, addr, cpu.a); else mem_set(*cpu.mem, addr, cpu.b);
            }
            cpu.pc += 3;
            break;
        }
        case 0x6: cpu.a = cpu.b; cpu.pc += 1; break;
        case 0x7: cpu.b = cpu.a; cpu.pc += 1; break;
        case 0x9: {
            Byte value;
            if (checked_h_load(cpu, value)) { cpu.a = value; cpu.pc += 1; }
            break;
        }
        case 0xA: {
            if (cpu.h >= MEM_SIZE) { std::cout << "H address outside memory: " << cpu.h << '\n'; break; }
            mem_set(*cpu.mem, cpu.h, cpu.a); cpu.pc += 1; break;
        }
        case 0xB:
            if (cpu.h >= MEM_SIZE) { std::cout << "H address outside memory: " << cpu.h << '\n'; }
            else ++cpu.h; cpu.pc += 1; break;
        case 0xC:
            if (cpu.h == 0) { std::cout << "H address underflow\n"; }
            else --cpu.h; cpu.pc += 1; break;
        case 0xD:
            cpu.a = static_cast<Byte>(cpu.h & 0xFFu); cpu.pc += 1; break;
        default:
            std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
            cpu.halted = true;
            break;
        }
        break;

    case 0x3:
        switch (subcode) {
        case 0x0:
        case 0x1:
        case 0x2: {
            Byte lo, hi;
            if (!pc_read(cpu, 1, lo) || !pc_read(cpu, 2, hi)) {
                std::cout << "PC outside memory\n";
                cpu.halted = true;
                break;
            }
            const std::uint16_t addr = static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
            if (addr >= MEM_SIZE) {
                std::cout << "jump address outside memory: " << addr << '\n';
                cpu.halted = true;
                break;
            }
            const bool should_jump = (subcode == 0x0) ||
                                     (subcode == 0x1 && cpu.f.z) ||
                                     (subcode == 0x2 && !cpu.f.z);
            if (should_jump) cpu.pc = addr;
            else cpu.pc += 3;
            break;
        }
        default:
            std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
            cpu.halted = true;
            break;
        }
        break;

    case 0x4:
        switch (subcode) {
        case 0x0:
            clear_screen(*cpu.mem);
            break;
        case 0x1:
            if (cpu.a >= SCREEN_WIDTH || cpu.b >= SCREEN_HEIGHT) {
                cpu.f.c = true;
            } else {
                plot(*cpu.mem, static_cast<int>(cpu.a), static_cast<int>(cpu.b));
                cpu.f.c = false;
            }
            break;
        case 0x2:
            if (cpu.a >= SCREEN_WIDTH || cpu.b >= SCREEN_HEIGHT) {
                cpu.f.c = true;
            } else {
                unplot(*cpu.mem, static_cast<int>(cpu.a), static_cast<int>(cpu.b));
                cpu.f.c = false;
            }
            break;
        case 0x3:
            show(*cpu.mem);
            break;
        default:
            std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
            cpu.halted = true;
            break;
        }
        cpu.pc += 1;
        break;

    case 0x5:
        switch (subcode) {
        case 0x0:
            if (!stack_push_byte(cpu.stack, cpu.a)) {
                std::cout << "stack overflow at 0x" << std::hex << cpu.stack.sp << std::dec << '\n';
                cpu.halted = true;
                break;
            }
            cpu.pc += 1;
            break;
        case 0x1: {
            Byte value = 0;
            if (!stack_pop_byte(cpu.stack, value)) {
                std::cout << "stack underflow at 0x" << std::hex << cpu.stack.sp << std::dec << '\n';
                cpu.halted = true;
                break;
            }
            cpu.a = value;
            cpu.pc += 1;
            break;
        }
        case 0x2:
            if (!stack_push_byte(cpu.stack, cpu.b)) {
                std::cout << "stack overflow at 0x" << std::hex << cpu.stack.sp << std::dec << '\n';
                cpu.halted = true;
                break;
            }
            cpu.pc += 1;
            break;
        case 0x3: {
            Byte value = 0;
            if (!stack_pop_byte(cpu.stack, value)) {
                std::cout << "stack underflow at 0x" << std::hex << cpu.stack.sp << std::dec << '\n';
                cpu.halted = true;
                break;
            }
            cpu.b = value;
            cpu.pc += 1;
            break;
        }
        case 0x4: {
            Byte lo, hi;
            if (!pc_read(cpu, 1, lo) || !pc_read(cpu, 2, hi)) {
                std::cout << "PC outside memory\n";
                cpu.halted = true;
                break;
            }
            const std::uint16_t ret = static_cast<std::uint16_t>(cpu.pc + 3);
            if (!stack_push_word(cpu.stack, ret)) {
                std::cout << "stack overflow at 0x" << std::hex << cpu.stack.sp << std::dec << '\n';
                cpu.halted = true;
                break;
            }
            cpu.pc = static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
            break;
        }
        case 0x5: {
            std::uint16_t ret = 0;
            if (!stack_pop_word(cpu.stack, ret)) {
                std::cout << "stack underflow at 0x" << std::hex << cpu.stack.sp << std::dec << '\n';
                cpu.halted = true;
                break;
            }
            cpu.pc = ret;
            break;
        }
        default:
            std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
            cpu.halted = true;
            break;
        }
        break;

    default:
        std::cout << "unknown opcode: 0x" << std::hex << static_cast<int>(op) << std::dec << '\n';
        cpu.halted = true;
        break;
    }
}

void dump_regs(const CPU& cpu) {
    std::cout << "pc=" << cpu.pc << " sp=" << cpu.stack.sp << " h=" << cpu.h
              << " a=" << static_cast<int>(cpu.a)
              << " b=" << static_cast<int>(cpu.b)
              << " z=" << (cpu.f.z ? 1 : 0) << " n=" << (cpu.f.n ? 1 : 0)
              << " c=" << (cpu.f.c ? 1 : 0) << " halted=" << (cpu.halted ? 1 : 0)
              << '\n';
}
