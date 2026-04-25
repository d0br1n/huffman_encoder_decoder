//
// Created by d0br1n on 4/15/26.
//
#pragma once
#ifndef HUFFMAN_EXSTRACREDIT2_CODE_H
#define HUFFMAN_EXSTRACREDIT2_CODE_H
#include <cstdint>
#include "Constants.h"

class Code {
public:
    uint32_t top;
    uint8_t bits[MAX_CODE_SIZE];
    bool push(uint8_t bit);
    bool pop();
    Code();
    ~Code();

};





#endif //HUFFMAN_EXSTRACREDIT2_CODE_H
