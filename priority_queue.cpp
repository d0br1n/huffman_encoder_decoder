//
// Created by d0br1n on 4/3/26.
//

#include "priority_queue.h"

#include <stop_token>

PriorityQueue::PriorityQueue() {
    capacity = 10;
    count = 0;
    heap = new TElem[capacity];
}

PriorityQueue::~PriorityQueue() {
    delete[] heap;
}

void PriorityQueue::resize() {
    TElem *newHeap = new TElem[this->capacity * 2];
    this->capacity *= 2;
    for (int i = 0; i < this->count; i++) {
        newHeap[i] = this->heap[i];
    }
    delete[] this->heap;
    this->heap = newHeap;
}

void PriorityQueue::push(TElem elem) {
    if (count == capacity) {
        resize();
    }
    heap[count] = elem;
    siftUp(count);
    count++;
}

void PriorityQueue::pop() {
    if (this->count == 0) {
        return;
    }
    this->heap[0] = this->heap[this->count - 1];
    this->count--;
    siftDown(0);
}

TElem PriorityQueue::top() {
    return this->heap[0];
}

bool PriorityQueue::isEmpty() {
    return this->count == 0;
}

int PriorityQueue::size() {
    return this->count;
}

void PriorityQueue::siftUp(int i) {
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (*(this->heap[i]) > *(this->heap[parent])) {
            std::swap(this->heap[i], this->heap[parent]);
            i = parent;
        }
        else {
            break;
        }
    }
}

void PriorityQueue::siftDown(int i) {
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;
        if (left < this->count && *(this->heap[left]) > *(this->heap[largest]))
            largest = left;
        if (right < this->count && *(this->heap[right]) > *(this->heap[largest]))
            largest = right;
        if (largest == i)
            break;
        std::swap(this->heap[i], this->heap[largest]);
        i = largest;
    }
}

