//
// Created by d0br1n on 4/18/26.
//

#pragma once
#ifndef HUFFMAN_EXSTRACREDIT2_HUFFMANTREE_H
#define HUFFMAN_EXSTRACREDIT2_HUFFMANTREE_H

#include "Constants.h"
#include "huffmanNode.h"
#include "priority_queue.h"
#include "Code.h"


class huffmanTree {
private:
    huffmanNode *root;
public:
    huffmanTree(uint64_t histogram[ALPHABET]);
    huffmanTree(uint16_t tree_size, uint8_t *tree_dump);
    ~huffmanTree();

    void buildCodeTable(Code table[ALPHABET]);
    void dumpTree(int &tree_size, uint8_t *buffer);
    huffmanNode* getRoot() const { return root; }

private:
    void buildCodeTable(huffmanNode *node, Code &c, Code table[ALPHABET]);
    void dumpTree(huffmanNode *node, int &index, uint8_t *buffer);
    int countUniqueSymbols(uint64_t histogram[ALPHABET]);
};



#endif //HUFFMAN_EXSTRACREDIT2_HUFFMANTREE_H
