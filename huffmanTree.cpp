#include "huffmanTree.h"
#include <stack>

huffmanTree::huffmanTree(uint64_t histogram[ALPHABET]) {
    PriorityQueue pq;
    for (int i = 0; i < ALPHABET; i++) {
        if (histogram[i] > 0) {
            pq.push(new huffmanNode(histogram[i], (uint8_t)i));
        }
    }

    if (pq.isEmpty()) {
        root = nullptr;
        return;
    }

    while (pq.size() > 1) {
        huffmanNode *left = pq.top();
        pq.pop();
        huffmanNode *right = pq.top();
        pq.pop();
        huffmanNode *parent = new huffmanNode(left->freq + right->freq, 0);
        parent->left = left;
        parent->right = right;
        pq.push(parent);
    }
    root = pq.top();
    pq.pop();
}

huffmanTree::huffmanTree(uint16_t tree_size, uint8_t *tree_dump) {
    std::stack<huffmanNode*> stack;
    for (uint16_t i = 0; i < tree_size; ++i) {
        if (tree_dump[i] == 'L') {
            uint8_t symbol = tree_dump[++i];
            stack.push(new huffmanNode(0, symbol));
        } else if (tree_dump[i] == 'I') {
            huffmanNode *right = stack.top();
            stack.pop();
            huffmanNode *left = stack.top();
            stack.pop();
            huffmanNode *parent = new huffmanNode(0, 0);
            parent->left = left;
            parent->right = right;
            stack.push(parent);
        }
    }
    root = stack.empty() ? nullptr : stack.top();
}

huffmanTree::~huffmanTree() {
    delete root;
}

void huffmanTree::buildCodeTable(Code table[ALPHABET]) {
    Code c;
    buildCodeTable(root, c, table);
}

void huffmanTree::buildCodeTable(huffmanNode *node, Code &c, Code table[ALPHABET]) {
    if (node == nullptr) return;
    if (node->left == nullptr && node->right == nullptr) {
        table[node->symbol] = c;
    } else {
        c.push(0);
        buildCodeTable(node->left, c, table);
        c.pop();
        c.push(1);
        buildCodeTable(node->right, c, table);
        c.pop();
    }
}

void huffmanTree::dumpTree(int &tree_size, uint8_t *buffer) {
    int index = 0;
    dumpTree(root, index, buffer);
    tree_size = index;
}

void huffmanTree::dumpTree(huffmanNode *node, int &index, uint8_t *buffer) {
    if (node == nullptr) return;
    dumpTree(node->left, index, buffer);
    dumpTree(node->right, index, buffer);
    if (node->left == nullptr && node->right == nullptr) {
        buffer[index++] = 'L';
        buffer[index++] = node->symbol;
    } else {
        buffer[index++] = 'I';
    }
}
