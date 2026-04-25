//
// Created by d0br1n on 4/3/26.
//

#include "huffmanNode.h"

huffmanNode::huffmanNode() {
    this->freq = 0;
    this->symbol = 0;
    this->left = nullptr;
    this->right = nullptr;
}

huffmanNode::huffmanNode(uint64_t freq, uint8_t symbol) {
    this->freq = freq;
    this->symbol = symbol;
    this->left = nullptr;
    this->right = nullptr;
}

huffmanNode::~huffmanNode() {
    if (this->left != nullptr)
        delete this->left;
    if (this->right != nullptr)
        delete this->right;
}

bool huffmanNode::operator<(const huffmanNode &other) const {
    return this->freq < other.freq;
}

bool huffmanNode::operator>(const huffmanNode &other) const {
    return this->freq > other.freq;
}
