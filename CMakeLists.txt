cmake_minimum_required(VERSION 4.1)
project(huffman_encoder_decoder)

set(CMAKE_CXX_STANDARD 20)

add_executable(huffman_encoder_decoder main.cpp
        priority_queue.cpp
        priority_queue.h
        huffmanNode.cpp
        huffmanNode.h
        Code.cpp
        Code.h
        Constants.h
        huffmanTree.cpp
        huffmanTree.h)
