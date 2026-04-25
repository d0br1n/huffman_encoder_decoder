//
// Created by d0br1n on 4/15/26.
//

#include "Code.h"

Code::Code() {
    top = 0;
    for (int i = 0; i < MAX_CODE_SIZE; i++) {
        bits[i] = 0;
    }
}

Code::~Code() {}

bool Code::pop() {
    if (top == 0) {
        return false;
    }
    top--;
    bits[top/8] &= ~(1 << (top%8));
    return true;
}

bool Code::push(uint8_t bit) {
    if (top/8 == MAX_CODE_SIZE) {
        return false;
    }
    if (bit == 1)
        bits[top/8] |= (1 << (top%8));
    top++;
    return true;
}