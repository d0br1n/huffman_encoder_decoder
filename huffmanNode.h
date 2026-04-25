//
// Created by d0br1n on 4/3/26.
//
#pragma once
#ifndef HUFFMAN_EXSTRACREDIT2_HUFFMANNODE_H
#define HUFFMAN_EXSTRACREDIT2_HUFFMANNODE_H

#include <cstdint>


class huffmanNode {
public:
    uint64_t freq;
    huffmanNode *left;
    huffmanNode *right;
    uint8_t symbol;

    huffmanNode();
    huffmanNode(uint64_t freq, uint8_t symbol);
    ~huffmanNode();
    bool operator<(const huffmanNode &other) const;
    bool operator>(const huffmanNode &other) const;

};


#endif //HUFFMAN_EXSTRACREDIT2_HUFFMANNODE_H