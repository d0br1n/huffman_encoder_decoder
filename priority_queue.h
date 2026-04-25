//
// Created by d0br1n on 4/3/26.
//
#pragma once
#ifndef HUFFMAN_EXSTRACREDIT2_PRIORITY_QUEUE_H
#define HUFFMAN_EXSTRACREDIT2_PRIORITY_QUEUE_H
#include <cstdint>
#include "huffmanNode.h"

typedef huffmanNode* TElem;
class PriorityQueue {
public:
    PriorityQueue();
    ~PriorityQueue();

    void push(TElem elem);
    void pop();
    TElem top();
    bool isEmpty();
    int size();

private:
    TElem* heap;
    int capacity;// number of elements that can be held in the queue
    int count;  //number of elements in the queue
    void resize();
    void siftUp(int i);
    void siftDown(int i);
};

#include "priority_queue.h"

#endif //HUFFMAN_EXSTRACREDIT2_PRIORITY_QUEUE_H