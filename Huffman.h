/*
    STUDENTS
Dennis Francisco Guimarães de Oliveira Baracho
Heitor Santos Maia
Lucas Rebouças Almeida
Marcos Vinícius Pimentel Gomes

*/

#ifndef HUFFMAN_H
#define HUFFMAN_H
#define MAX_HEIGHT 50
#define MAX_WIDTH 300

#include "Heap.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

extern const char *ascii[256];

typedef struct HuffmanNode {
  unsigned char c;
  int freq;
  struct HuffmanNode *left;
  struct HuffmanNode *right;
} Node;

typedef struct HuffmanTree {
  Node *root;
  int *frequencyTable;
  int tableSize;
} Tree;

bool isLessHuffman(void *pA, void *pB);
void countFrequencies(const char *filename, int *frequencyTable);

Node *createNode(unsigned char c, int freq);
Tree *huffman(const char *filename);
Tree *createHuffmanTree(int *frequencyTable);

void generateDictionary(Node *root, char dictionary[256][256], char path[256],
                        int index);

void encode(FILE *input, FILE *output, char codes[256][256]);
bool decode(Node *root, FILE *input, FILE *output);

Tree *compress(const char *extension, const char *inputName, char *outputName);
Tree *decompress(const char *inputName, char *outputName);

void freeTree(Tree *tree);
void freeTreeNodes(Node *root);

int treeHeight(Node *root);
void writeNode(char matrix[MAX_HEIGHT][MAX_WIDTH], int row, int col,
               Node *node);
void printTree(Node *root);
void buildTreeMatrix(Node *root, char matrix[MAX_HEIGHT][MAX_WIDTH], int row,
                     int col, int spacing);
#endif
