#include <iostream>
#include <fstream>
#include <vector>
#include <unistd.h>
#include <fcntl.h>
#include "huffmanTree.h"
#include "Constants.h"

struct Header {
    uint32_t magic;
    uint16_t tree_size;
    uint64_t file_size;
};

void write_bit(int fd, uint8_t bit, uint8_t &buffer, uint8_t &count) {
    if (bit == 1) {
        buffer |= (1 << count);
    }
    count++;
    if (count == 8) {
        write(fd, &buffer, 1);
        buffer = 0;
        count = 0;
    }
}

void flush_bits(int fd, uint8_t &buffer, uint8_t &count) {
    if (count > 0) {
        write(fd, &buffer, 1);
        buffer = 0;
        count = 0;
    }
}

int main(int argc, char *argv[]) {
    int opt;
    char *input_path = nullptr;
    char *output_path = nullptr;
    bool decode = false;

    while ((opt = getopt(argc, argv, "i:o:d")) != -1) {
        switch (opt) {
            case 'i':
                input_path = optarg;
                break;
            case 'o':
                output_path = optarg;
                break;
            case 'd':
                decode = true;
                break;
            default:
                std::cerr << "Usage: " << argv[0] << " [-d] -i infile -o outfile" << std::endl;
                return 1;
        }
    }

    if (!input_path || !output_path) {
        std::cerr << "Usage: " << argv[0] << " [-d] -i infile -o outfile" << std::endl;
        return 1;
    }

    int infile = open(input_path, O_RDONLY);
    if (infile < 0) {
        perror("Error opening input file");
        return 1;
    }

    int outfile = open(output_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (outfile < 0) {
        perror("Error opening output file");
        close(infile);
        return 1;
    }

    if (decode) {
        Header header;
        if (read(infile, &header, sizeof(Header)) != sizeof(Header)) {
            std::cerr << "Error reading header" << std::endl;
            close(infile);
            close(outfile);
            return 1;
        }

        if (header.magic != MAGIC) {
            std::cerr << "Invalid magic number! Not a Huffman encoded file." << std::endl;
            close(infile);
            close(outfile);
            return 1;
        }

        uint8_t tree_dump[MAX_TREE_SIZE];
        if (header.tree_size > 0) {
            if (read(infile, tree_dump, header.tree_size) != header.tree_size) {
                std::cerr << "Error reading tree dump" << std::endl;
                close(infile);
                close(outfile);
                return 1;
            }
        }

        huffmanTree tree(header.tree_size, tree_dump);
        huffmanNode *current = tree.getRoot();

        if (current == nullptr) {
            close(infile);
            close(outfile);
            return 0;
        }

        uint64_t decoded_bytes = 0;
        uint8_t buffer;
        while (decoded_bytes < header.file_size && read(infile, &buffer, 1) > 0) {
            for (int i = 0; i < 8 && decoded_bytes < header.file_size; ++i) {
                uint8_t bit = (buffer >> i) & 1;
                if (bit == 0) current = current->left;
                else current = current->right;

                if (current->left == nullptr && current->right == nullptr) {
                    write(outfile, &current->symbol, 1);
                    decoded_bytes++;
                    current = tree.getRoot();
                }
            }
        }
    } else {
        uint64_t histogram[ALPHABET] = {0};
        uint8_t read_buffer[BLOCK];
        ssize_t bytes_read;
        uint64_t file_size = 0;
        uint32_t unique_symbols = 0;

        while ((bytes_read = read(infile, read_buffer, BLOCK)) > 0) {
            for (ssize_t i = 0; i < bytes_read; i++) {
                if (histogram[read_buffer[i]] == 0) unique_symbols++;
                histogram[read_buffer[i]]++;
                file_size++;
            }
        }

        huffmanTree tree(histogram);
        Code codeTable[ALPHABET];
        tree.buildCodeTable(codeTable);

        Header header;
        header.magic = MAGIC;
        header.tree_size = (unique_symbols > 0) ? (3 * unique_symbols - 1) : 0;
        header.file_size = file_size;

        write(outfile, &header, sizeof(Header));

        if (unique_symbols > 0) {
            uint8_t tree_buffer[MAX_TREE_SIZE];
            int tree_dump_size = 0;
            tree.dumpTree(tree_dump_size, tree_buffer);
            write(outfile, tree_buffer, tree_dump_size);
        }

        lseek(infile, 0, SEEK_SET);
        uint8_t bit_buffer = 0;
        uint8_t bit_count = 0;

        while ((bytes_read = read(infile, read_buffer, BLOCK)) > 0) {
            for (ssize_t i = 0; i < bytes_read; i++) {
                Code c = codeTable[read_buffer[i]];
                for (uint32_t j = 0; j < c.top; j++) {
                    uint8_t bit = (c.bits[j / 8] >> (j % 8)) & 1;
                    write_bit(outfile, bit, bit_buffer, bit_count);
                }
            }
        }

        flush_bits(outfile, bit_buffer, bit_count);
    }

    close(infile);
    close(outfile);

    return 0;
}
