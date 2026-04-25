# huffman_encoder_decoder

A small C++20 command-line utility that compresses and decompresses files using a Huffman tree.

## What It Does

- Encodes a file into a custom `.huff` binary format.
- Decodes that `.huff` file back to the original bytes.
- Stores a compact tree dump and original file size in a header.

## Project Layout

- `main.cpp` - CLI parsing, file I/O, encode/decode flow
- `huffmanTree.h` / `huffmanTree.cpp` - tree construction, serialization, and code table generation
- `huffmanNode.h` / `huffmanNode.cpp` - tree node representation
- `priority_queue.h` / `priority_queue.cpp` - heap-backed priority queue for tree building
- `Code.h` / `Code.cpp` - bit-code container used for symbol encoding
- `Constants.h` - constants like `ALPHABET`, `BLOCK`, and `MAGIC`

## Build

This project uses CMake and requires a C++20 compiler.

```bash
cmake -S . -B build
cmake --build build
```

The executable is generated as:

- `build/huffman_encoder_decoder`

## Usage

General syntax:

```bash
./build/huffman_encoder_decoder [-d] -i <input_file> -o <output_file>
```

### Encode (compress)

```bash
./build/huffman_encoder_decoder -i input.txt -o output.huff
```

### Decode (decompress)

```bash
./build/huffman_encoder_decoder -d -i output.huff -o restored.txt
```

## File Format (High-Level)

The encoder writes:

1. A header containing:
   - `magic` (format marker)
   - `tree_size`
   - `file_size` (original byte count)
2. A serialized Huffman tree dump
3. Encoded bitstream payload

The decoder validates `magic`, rebuilds the tree from the dump, then decodes bits until `file_size` bytes are restored.

## Notes and Limitations

- Current implementation uses POSIX file APIs (`open`, `read`, `write`, `lseek`), so it is intended for Unix-like systems.
- The binary format is tied to the current `Header` memory layout (endianness/packing), so files are safest when encoded and decoded on compatible platforms/builds.
- Error handling is basic; malformed input may fail with a generic error message.

## Quick Check

```bash
echo "hello huffman" > sample.txt
./build/huffman_encoder_decoder -i sample.txt -o sample.huff
./build/huffman_encoder_decoder -d -i sample.huff -o sample.out
diff sample.txt sample.out
```

If `diff` prints nothing, encode/decode round-trip succeeded.



