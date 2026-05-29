# File Compressor (Huffman Coding)

![Language](https://img.shields.io/badge/Language-C11-blue)
![Course](https://img.shields.io/badge/Course-Data%20Structures%20II-purple)
![Algorithm](https://img.shields.io/badge/Algorithm-Huffman%20Coding-green)
![Data Structure](https://img.shields.io/badge/Data%20Structure-Generic%20Min--Heap-orange)
![Dependencies](https://img.shields.io/badge/Dependencies-Zero%20External%20Libs-brightgreen)

A lossless binary file compressor and decompressor built from scratch in **pure C11** as a final academic project for **Data Structures II** (*Estrutura de Dados II*). Implemented with zero external compression libraries, it combines a reusable **generic pointer-based Min-Heap**, **bit-level I/O**, custom binary serialization (`.huf`), and strict compiler/sanitizer checks (`-Wall -Werror -Wextra -Wshadow` with ASan, UBSan, and LeakSanitizer).

**Authors:**
- Dennis Francisco Guimarães de Oliveira Baracho
- Heitor Santos Maia
- Lucas Rebouças Almeida
- Marcos Vinícius Pimentel Gomes

---

## Demo

![File Compressor Demo](demo.gif)

---

## Highlights & Engineering Features

- **Pure C11, Zero External Dependencies:** Built using only the C standard library and math library (`-lm`).
- **Generic Min-Heap (`void *`):** Reusable priority queue (`Heap.h` / `Heap.c`) accepting custom comparator (`isLess`) and destructor (`freeKey`) function pointers.
- **Bit-Level Packing & Decoding:** Performs sub-byte bitwise serialization (`<<`, `|`, `>>`) in `encode` and `decode`, reconstructing exact byte counts via `root->freq` to discard trailing padding bits without corrupting binary or text data.
- **Edge-Case Resilience:** Safely handles empty files (`0` bytes), single-symbol files (inserting a sentinel node so a valid prefix code exists), and filename collisions (automatically appending `(1)` before the extension).
- **Interactive Inspection Tools:** Includes a 256-entry ASCII/byte frequency table and an ASCII art Huffman tree renderer directly in the terminal.
- **Strict Memory & Warning Discipline:** Configured with `-Wall -Werror -Wextra -Wshadow` and `-fsanitize=address,undefined,leak` in the `Makefile` to catch memory leaks and undefined behavior.

---

## How It Works

1. **Frequency Analysis (`countFrequencies`):** Reads the input file in binary mode (`"rb"`) and tallies occurrences across all 256 possible byte values (`0x00`–`0xFF`).
2. **Huffman Tree Construction (`createHuffmanTree`):** Inserts every active byte symbol into a binary Min-Heap ordered by frequency (`isLessHuffman`), then repeatedly extracts the two lowest-frequency nodes and merges them into an internal node until a single optimal prefix-free root remains.
3. **Code Dictionary Generation (`generateDictionary`):** Traverses the Huffman tree (`0` for left edges, `1` for right edges) to map each leaf byte to its variable-length prefix bitstring.
4. **Bit-Level Compression (`compress` / `encode`):** Writes the `.huf` binary header (frequency table + original extension), packs variable-length bit codes into 8-bit bytes, and reports the achieved compression ratio.
5. **Deterministic Decompression (`decompress` / `decode`):** Reads the `.huf` header, rebuilds the exact same Huffman tree, restores the original file extension, and walks the tree bit-by-bit until `root->freq` symbols have been decoded.

---

## `.huf` Binary File Format

| Field | Size | Description |
| :--- | :--- | :--- |
| **Frequency Table** | `1024 bytes` (`256 × 4-byte int`) | Byte occurrence counts used to deterministically rebuild the Huffman tree. |
| **Original Extension** | `10 bytes` (`char[10]`) | Stores the source file extension (defaults to `.txt` if none) to restore on decompression. |
| **Encoded Bitstream** | Variable | Bit-packed Huffman payload padded to the final byte boundary. |

---

## Complexity Analysis

Let $N$ be the input file size in bytes, $K \le 256$ the number of distinct byte symbols, and $B$ the total number of encoded bits:

| Operation | Time Complexity | Space Complexity |
| :--- | :--- | :--- |
| **Frequency Counting** | $O(N)$ | $O(1)$ *(fixed 256-int table)* |
| **Huffman Tree Construction** | $O(K \log K)$ | $O(K)$ |
| **Dictionary Generation** | $O(K)$ | $O(K^2)$ *(256×256 code table)* |
| **File Encoding** | $O(N + B)$ | $O(1)$ *(streaming byte buffer)* |
| **File Decoding** | $O(B)$ | $O(1)$ *(streaming byte buffer)* |

---

## Project Structure

- `main.c`: Interactive CLI menu handling compression, frequency inspection, tree visualization, decompression, and exit.
- `Huffman.h` / `Huffman.c`: Frequency analysis (`countFrequencies`), Huffman tree construction (`createHuffmanTree`), code dictionary generation (`generateDictionary`), bit-level encoding/decoding (`encode` / `decode`), file compression/decompression (`compress` / `decompress`), and ASCII tree printing (`printTree`).
- `Heap.h` / `Heap.c`: Generic min-heap implementation (`createHeap`, `minHeapify`, `insertHeap`, `extractMin`, `freeHeap`).
- `Makefile`: Automates strict compilation, sanitizer-enabled execution, and cleanup.
- `demo.gif`: Terminal recording demonstrating compression, frequency listing, and decompression.

---

## How to Compile and Run

### Requirements
- `gcc` compiler (with C11 support)
- `make`
- `libasan` / AddressSanitizer *(if using the default sanitizer flags in `Makefile`)*

### Commands

Compile the project (generates `Huffman.exe`):
```bash
make
```

> **Note:** If `libasan` is not installed on your system, override `CFLAGS` and `LDFLAGS` when building:
> ```bash
> make CFLAGS="-O0 -std=c11 -Wall -Wextra" LDFLAGS=""
> ```

Compile and run:
```bash
make run
```

Or run directly after compiling:
```bash
./Huffman.exe
```

Clean object files (`.o`) and the executable:
```bash
make clean
```

---

## How to Use

When starting `./Huffman.exe`, the interactive menu is displayed:

```text
Options Menu:
1. Compress a file
2. Count character occurrences in the text file
3. Print the Huffman tree for the text file
4. Decompress a file
5. Exit
```

1. **Compress a file (`1`):** Enter the input filename (e.g., `Huffman.c`) and the output base name (e.g., `out`). The program generates `out.huf` and prints the compression statistics.
2. **View character frequencies (`2`):** *(Requires an active Huffman tree from option `1` or `4`)* Prints the ASCII code, character, and frequency for each byte found.
3. **Print Huffman tree (`3`):** *(Requires an active Huffman tree)* Renders the Huffman tree structure in ASCII.
4. **Decompress a file (`4`):** Enter the `.huf` filename (e.g., `out.huf`) and the desired output filename (e.g., `restored.c`).
5. **Exit (`5`):** Frees the Huffman tree and terminates the program.
