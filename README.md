# File Compressor (Huffman Coding)

C implementation of a lossless file compressor and decompressor using **Huffman Coding** and a generic **Min-Heap**, featuring an interactive CLI, ASCII frequency table, and terminal Huffman tree visualization.

**Authors:**
- Dennis Francisco Guimarães de Oliveira Baracho
- Heitor Santos Maia
- Lucas Rebouças Almeida
- Marcos Vinícius Pimentel Gomes

---

## Demo

![File Compressor Demo](demo.gif)

---

## Features

- **Lossless Compression (`.huf`):** Compresses files using variable-length prefix codes based on byte frequency, writing the frequency table header and bit-packed payload to a `.huf` archive and reporting original vs. compressed sizes.
- **Lossless Decompression:** Reconstructs the Huffman tree from the `.huf` header and decodes the bit stream back into the original file.
- **Byte Frequency Table:** Displays the ASCII/byte code, character representation, and occurrence count for every symbol in the processed file.
- **ASCII Huffman Tree Visualization:** Renders the generated Huffman tree directly in the terminal.
- **Generic Min-Heap:** Uses a pointer-based binary min-heap with a custom comparator function to build the Huffman tree in $O(n \log n)$ time.

---

## Project Structure

- `main.c`: Interactive CLI menu handling compression, frequency inspection, tree visualization, decompression, and exit.
- `Huffman.h` / `Huffman.c`: Frequency analysis (`frequenciaHuffman`), Huffman tree construction (`criarArvoreHuffman`), code dictionary generation (`gerarDicionario`), bit-level encoding/decoding (`codificar` / `decodificar`), file compression/decompression (`comprimir` / `descomprimir`), and ASCII tree printing (`imprimirArvore`).
- `Heap.h` / `Heap.c`: Generic min-heap implementation (`criarHeap`, `minHeapify`, `inserir`, `retiraMinimo`, `liberarHeap`).
- `Makefile`: Automates compilation, execution, and cleanup.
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
Menu de Opcoes:
1. Comprimir um arquivo
2. Contagem de ocorrencias no arquivo de texto
3. Imprimir o codigo de Huffman para o arquivo de texto
4. Descomprimir um arquivo
5. Sair
```

1. **Compress a file (`1`):** Enter the input filename (e.g., `Huffman.c`) and the output base name (e.g., `out`). The program generates `out.huf` and prints the compression statistics.
2. **View character frequencies (`2`):** *(Requires an active Huffman tree from option `1` or `4`)* Prints the ASCII code, character, and frequency for each byte found.
3. **Print Huffman tree (`3`):** *(Requires an active Huffman tree)* Renders the Huffman tree structure in ASCII.
4. **Decompress a file (`4`):** Enter the `.huf` filename (e.g., `out.huf`) and the desired output filename (e.g., `restored.c`).
5. **Exit (`5`):** Frees the Huffman tree and terminates the program.
