#include "stack.hpp"

bool stack_push_byte(Stack& stack, Byte value) {
    if (stack.mem == nullptr || stack.sp < STACK_LO) {
        return false;
    }
    mem_set(*stack.mem, stack.sp, value);
    --stack.sp;
    return true;
}

bool stack_pop_byte(Stack& stack, Byte& out) {
    if (stack.mem == nullptr || stack.sp >= STACK_HI) {
        return false;
    }
    ++stack.sp;
    out = mem_get(*stack.mem, stack.sp);
    return true;
}

bool stack_push_word(Stack& stack, std::uint16_t value) {
    if (stack.sp < STACK_LO + 1) {
        return false;
    }
    if (!stack_push_byte(stack, static_cast<Byte>(value & 0xFFu))) {
        return false;
    }
    if (!stack_push_byte(stack, static_cast<Byte>((value >> 8) & 0xFFu))) {
        ++stack.sp;
        return false;
    }
    return true;
}

bool stack_pop_word(Stack& stack, std::uint16_t& out) {
    Byte hi = 0;
    Byte lo = 0;
    if (!stack_pop_byte(stack, hi)) {
        return false;
    }
    if (!stack_pop_byte(stack, lo)) {
        --stack.sp;
        return false;
    }
    out = static_cast<std::uint16_t>(lo | (static_cast<std::uint16_t>(hi) << 8));
    return true;
}
