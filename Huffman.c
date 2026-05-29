/*
    STUDENTS
Dennis Francisco Guimarães de Oliveira Baracho
Heitor Santos Maia
Lucas Rebouças Almeida
Marcos Vinícius Pimentel Gomes

*/

#include "Huffman.h"
#include "Heap.h"
#include <string.h>

const char *ascii[256] = {
    "NUL", "SOH", "STX", "ETX", "EOT", "ENQ", "ACK", "BEL", "BS",  "HT",  "LF",
    "VT",  "FF",  "CR",  "SO",  "SI",  "DLE", "DC1", "DC2", "DC3", "DC4", "NAK",
    "SYN", "ETB", "CAN", "EM",  "SUB", "ESC", "FS",  "GS",  "RS",  "US",

    " ",   "!",   "\"",  "#",   "$",   "%%",  "&",   "\'",  "(",   ")",   "*",
    "+",   ",",   "-",   ".",   "/",

    "0",   "1",   "2",   "3",   "4",   "5",   "6",   "7",   "8",   "9",   ":",
    ";",   "<",   "=",   ">",   "?",

    "@",   "A",   "B",   "C",   "D",   "E",   "F",   "G",   "H",   "I",   "J",
    "K",   "L",   "M",   "N",   "O",

    "P",   "Q",   "R",   "S",   "T",   "U",   "V",   "W",   "X",   "Y",   "Z",
    "[",   "\\",  "]",   "^",   "_",

    "`",   "a",   "b",   "c",   "d",   "e",   "f",   "g",   "h",   "i",   "j",
    "k",   "l",   "m",   "n",   "o",

    "p",   "q",   "r",   "s",   "t",   "u",   "v",   "w",   "x",   "y",   "z",
    "{",   "|",   "}",   "~",   "DEL",

    "Ç",   "ü",   "é",   "â",   "ä",   "à",   "å",   "ç",   "ê",   "ë",   "è",
    "ï",   "î",   "ì",   "Ä",   "Å",   "É",   "æ",   "Æ",   "ô",   "ö",   "ò",
    "û",   "ù",   "ÿ",   "Ö",   "Ü",   "¢",   "£",   "¥",   "₧",   "ƒ",

    "á",   "í",   "ó",   "ú",   "ñ",   "Ñ",   "ª",   "º",   "¿",   "⌐",   "¬",
    "½",   "¼",   "¡",   "«",   "»",   "░",   "▒",   "▓",   "│",   "┤",   "Á",
    "Â",   "À",   "©",   "╣",   "║",   "╗",   "╝",   "¢",   "¥",   "┐",

    "└",   "┴",   "┬",   "├",   "─",   "┼",   "ã",   "Ã",   "╚",   "╔",   "╩",
    "╦",   "╠",   "═",   "╬",   "¤",   "ð",   "Ð",   "Ê",   "Ë",   "È",   "ı",
    "Í",   "Î",   "Ï",   "┘",   "┌",   "█",   "▄",   "¦",   "Ì",   "▀",

    "Ó",   "ß",   "Ô",   "Ò",   "õ",   "Õ",   "µ",   "þ",   "Þ",   "Ú",   "Û",
    "Ù",   "ý",   "Ý",   "¯",   "´",   "≡",   "±",   "‗",   "¾",   "¶",   "§",
    "÷",   "¸",   "°",   "¨",   "·",   "¹",   "³",   "²",   "■",   " "};

bool isLessHuffman(void *pA, void *pB) {
  if (pA == NULL || pB == NULL) {
    printf("Error: Node pointer is null\n");
    return false;
  }
  Node *nodeA = (Node *)pA;
  Node *nodeB = (Node *)pB;

  return (nodeA->freq <= nodeB->freq);
}

void countFrequencies(const char *filename, int *frequencyTable) {
  if (filename == NULL || frequencyTable == NULL) {
    printf("Error: Filename or frequency table is null\n");
    return;
  }

  for (int i = 0; i < 256; i++) {
    frequencyTable[i] = 0;
  }

  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    printf("Error opening file!\n");
    return;
  }

  int byteRead = fgetc(file);

  while (byteRead != EOF) {
    frequencyTable[byteRead]++;
    byteRead = fgetc(file);
  }
  fclose(file);
}

Node *createNode(unsigned char c, int freq) {
  Node *newNode = malloc(sizeof(Node));
  if (newNode == NULL) {
    printf("Error: Failed to allocate memory for node\n");
    return NULL;
  }
  newNode->c = c;
  newNode->freq = freq;
  newNode->left = NULL;
  newNode->right = NULL;

  return newNode;
}

Tree *huffman(const char *filename) {
  if (filename == NULL) {
    printf("Error: Filename is null\n");
    return NULL;
  }

  int tempTable[256] = {0};
  countFrequencies(filename, tempTable);

  return createHuffmanTree(tempTable);
}

Tree *createHuffmanTree(int *frequencyTable) {
  if (frequencyTable == NULL) {
    printf("Error: Frequency table is null\n");
    return NULL;
  }

  Node *x, *y, *z;

  Heap *heap = createHeap(256);

  if (heap == NULL) {
    printf("Error: Failed to create heap\n");
    return NULL;
  }
  if (heap->array == NULL) {
    printf("Error: Failed to allocate memory for heap array\n");
    free(heap);
    return NULL;
  }

  Tree *tree = malloc(sizeof(Tree));

  if (tree == NULL) {
    printf("Error: Failed to allocate memory for Huffman tree\n");
    free(heap->array);
    free(heap);
    return NULL;
  }
  tree->root = NULL;
  tree->frequencyTable = NULL;
  tree->tableSize = 0;

  tree->frequencyTable = malloc(256 * sizeof(int));

  if (tree->frequencyTable == NULL) {
    printf("Error: Failed to allocate memory for tree frequency table\n");
    freeTree(tree);
    free(heap->array);
    free(heap);
    return NULL;
  }
  tree->tableSize = 256;

  for (int i = 0; i < 256; i++) {
    tree->frequencyTable[i] = frequencyTable[i];
  }

  for (int i = 0; i < 256; i++) {
    if (tree->frequencyTable[i] > 0) {
      z = createNode((unsigned char)i, tree->frequencyTable[i]);
      if (z == NULL) {
        printf("Error: Failed to create node for character %d\n", i);
        freeTree(tree);
        free(heap->array);
        free(heap);
        return NULL;
      }
      insertHeap(heap, z, isLessHuffman);
    }
  }

  if (heap->size == 0) {
    tree->root = createNode('$', 0);
    free(heap->array);
    free(heap);
    return tree;
  }

  if (heap->size == 1) {
    z = createNode('$', 0);
    insertHeap(heap, z, isLessHuffman);
  }

  while (heap->size > 1) {
    x = extractMin(heap, isLessHuffman);
    y = extractMin(heap, isLessHuffman);
    z = createNode('$', x->freq + y->freq);
    if (z == NULL) {
      printf("Error: Failed to create internal node for nodes %c and %c\n",
             x->c, y->c);
      freeTree(tree);
      free(heap->array);
      free(heap);
      return NULL;
    }

    z->left = x;
    z->right = y;
    z->freq = x->freq + y->freq;

    insertHeap(heap, z, isLessHuffman);
  }

  tree->root = extractMin(heap, isLessHuffman);
  free(heap->array);
  free(heap);
  return tree;
}

void generateDictionary(Node *root, char dictionary[256][256], char path[256],
                        int index) {
  if (root == NULL || dictionary == NULL || path == NULL) {
    printf("Error: Root, dictionary, or path is null\n");
    return;
  }

  if (root->left == NULL && root->right == NULL) {
    path[index] = '\0';
    strcpy(dictionary[root->c], path);
    return;
  }

  path[index] = '0';
  generateDictionary(root->left, dictionary, path, index + 1);

  path[index] = '1';
  generateDictionary(root->right, dictionary, path, index + 1);
}

void encode(FILE *input, FILE *output, char codes[256][256]) {
  if (input == NULL || output == NULL || codes == NULL) {
    printf("Error: Input file, output file, or codes table is null\n");
    return;
  }

  int byteRead;
  unsigned char outputByte = 0;
  int bitCount = 0;

  rewind(input);

  while ((byteRead = fgetc(input)) != EOF) {
    char *code = codes[(unsigned char)byteRead];

    for (int i = 0; code[i] != '\0'; i++) {
      outputByte = outputByte << 1;

      if (code[i] == '1') {
        outputByte = outputByte | 1;
      }

      bitCount++;

      if (bitCount == 8) {
        fputc(outputByte, output);

        outputByte = 0;
        bitCount = 0;
      }
    }
  }

  if (bitCount > 0) {
    outputByte = outputByte << (8 - bitCount);
    fputc(outputByte, output);
  }
}

bool decode(Node *root, FILE *input, FILE *output) {
  if (root == NULL || input == NULL || output == NULL) {
    printf("Error: Root, input file, or output file is null\n");
    return false;
  }

  if (root->freq == 0) {
    return true;
  }

  if (root->freq < 0) {
    printf("Error: Root frequency is negative, unable to decode\n");
    return false;
  }

  Node *current = root;
  unsigned char byte;

  int totalChars = root->freq;
  int printedChars = 0;

  while (fread(&byte, 1, 1, input) == 1) {
    for (int i = 7; i >= 0; i--) {
      int bit = (byte >> i) & 1;

      if (bit == 0) {
        current = current->left;
      } else {
        current = current->right;
      }

      if (current->left == NULL && current->right == NULL) {
        fputc(current->c, output);
        current = root;
        printedChars++;

        if (printedChars == totalChars)
          return true;
      }
    }
  }
  return false;
}

Tree *compress(const char *extension, const char *inputName, char *outputName) {
  if (inputName == NULL || outputName == NULL) {
    printf("Error: Input or output filename is null\n");
    return NULL;
  }
  char dictionary[256][256] = {0};

  strcat(outputName, ".huf");

  if (strcmp(inputName, outputName) == 0) {
    char *dot = strrchr(outputName, '.');
    if (dot != NULL) {
      *dot = '\0';
    }
    strcat(outputName, "(1).huf");
  }

  FILE *input = fopen(inputName, "rb");
  if (input == NULL) {
    printf("\n\tFailed to open file! Returning to main menu!\n\n");
    return NULL;
  }
  FILE *output = fopen(outputName, "wb");
  if (output == NULL) {
    fclose(input);
    printf("\n\tFailed to open file! Returning to main menu!\n\n");
    return NULL;
  }

  fseek(input, 0, SEEK_END);
  long inputSize = ftell(input);
  fseek(input, 0, SEEK_SET);

  Tree *tree = huffman(inputName);

  if (tree == NULL) {
    printf("Error creating Huffman tree.\n");
    fclose(input);
    fclose(output);
    return NULL;
  }

  char path[256];
  generateDictionary(tree->root, dictionary, path, 0);

  fwrite(tree->frequencyTable, sizeof(int), 256, output);
  fwrite(extension, sizeof(char), 10, output);
  encode(input, output, dictionary);

  fseek(output, 0, SEEK_END);
  long outputSize = ftell(output);
  fseek(output, 0, SEEK_SET);

  float ratio = (inputSize > 0) ? ((float)outputSize / inputSize * 100.0f) : 0.0f;
  printf("\n\tCompressed!\nOriginal Size: %ld bytes (100%%)\nCompressed Size: "
         "%ld bytes (%.2f%%)\n\n",
         inputSize, outputSize, ratio);
  fclose(input);
  fclose(output);
  return tree;
}

Tree *decompress(const char *inputName, char *outputName) {
  FILE *input = fopen(inputName, "rb");
  FILE *output = NULL;

  if (input == NULL) {
    printf("\n\tError opening compressed file\n");
    return NULL;
  }

  int recoveredTable[256] = {0};
  if (fread(recoveredTable, sizeof(int), 256, input) != 256) {
    printf("\n\tError reading frequency table from compressed file\n");
    fclose(input);
    return NULL;
  }

  char recoveredExtension[10] = {0};
  if (fread(recoveredExtension, sizeof(char), 10, input) != 10) {
    printf("\n\tError reading extension from compressed file\n");
    fclose(input);
    return NULL;
  }

  char *dotHuf = strrchr(outputName, '.');
  if (dotHuf != NULL) {
    *dotHuf = '\0';
  }

  if (strlen(recoveredExtension) > 0) {
    strcat(outputName, recoveredExtension);
  } else {
    strcat(outputName, ".txt");
  }

  if (strcmp(inputName, outputName) == 0) {
    char *dot = strrchr(outputName, '.');
    if (dot != NULL) {
      *dot = '\0';
    }
    strcat(outputName, "(1)");
    if (strlen(recoveredExtension) > 0) {
      strcat(outputName, recoveredExtension);
    } else {
      strcat(outputName, ".txt");
    }
  }

  output = fopen(outputName, "wb");
  if (output == NULL) {
    printf("\n\tError creating output file\n");
    fclose(input);
    return NULL;
  }
  Tree *recoveredTree = createHuffmanTree(recoveredTable);

  bool decodeSuccess = decode(recoveredTree->root, input, output);

  if (decodeSuccess) {
    printf("\n\tFile decompressed successfully...\n\tOutput filename: %s\n",
           outputName);
  } else {
    printf("\n\tError decompressing file\n");
    freeTree(recoveredTree);
    recoveredTree = NULL;
  }

  fclose(input);
  fclose(output);
  return recoveredTree;
}

void freeTree(Tree *tree) {
  if (tree == NULL)
    return;

  if (tree->root != NULL)
    freeTreeNodes(tree->root);
  if (tree->frequencyTable != NULL)
    free(tree->frequencyTable);
  free(tree);
}

void freeTreeNodes(Node *root) {
  if (root == NULL)
    return;

  freeTreeNodes(root->left);
  freeTreeNodes(root->right);
  free(root);
}

int treeHeight(Node *root) {
  if (root == NULL)
    return 0;

  int leftH = treeHeight(root->left);
  int rightH = treeHeight(root->right);

  return (leftH > rightH) ? leftH + 1 : rightH + 1;
}

void writeNode(char matrix[MAX_HEIGHT][MAX_WIDTH], int row, int col,
               Node *node) {
  if (matrix == NULL || node == NULL) {
    printf("Error: Matrix or node is null\n");
    return;
  }
  if (row < 0 || row >= MAX_HEIGHT || col < 0 || col >= MAX_WIDTH) {
    printf("Error: Row or column out of matrix bounds\n");
    return;
  }

  char text[30];

  if (node->left == NULL && node->right == NULL) {
    snprintf(text, sizeof(text), "[%s|%d]", ascii[(int)node->c], node->freq);
  } else {
    snprintf(text, sizeof(text), "[*|%d]", node->freq);
  }

  int length = (int)strlen(text);

  for (int i = 0; i < length; i++) {
    if (col + i >= 0 && col + i < MAX_WIDTH) {
      matrix[row][col + i] = text[i];
    }
  }
}

void buildTreeMatrix(Node *root, char matrix[MAX_HEIGHT][MAX_WIDTH], int row,
                     int col, int spacing) {
  if (root == NULL)
    return;

  writeNode(matrix, row, col, root);

  if (root->left != NULL) {
    matrix[row + 1][col - spacing / 2] = '/';
    buildTreeMatrix(root->left, matrix, row + 2, col - spacing / 2,
                    spacing / 2);
  }

  if (root->right != NULL) {
    matrix[row + 1][col + spacing / 2] = '\\';
    buildTreeMatrix(root->right, matrix, row + 2, col + spacing / 2,
                    spacing / 2);
  }
}

void printTree(Node *root) {
  if (root == NULL) {
    printf("Error: Root is null\n");
    return;
  }

  char matrix[MAX_HEIGHT][MAX_WIDTH];

  for (int i = 0; i < MAX_HEIGHT; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      matrix[i][j] = ' ';
    }
  }

  int h = treeHeight(root);

  int startCol = MAX_WIDTH / 4;
  int startSpacing = MAX_WIDTH / 4;

  buildTreeMatrix(root, matrix, 0, startCol, startSpacing);

  for (int i = 0; i < h * 2; i++) {
    for (int j = 0; j < MAX_WIDTH; j++) {
      printf("%c", matrix[i][j]);
    }
    printf("\n");
  }
}
