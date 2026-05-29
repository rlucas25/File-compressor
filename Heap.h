/*
    STUDENTS
Dennis Francisco Guimarães de Oliveira Baracho
Heitor Santos Maia
Lucas Rebouças Almeida
Marcos Vinícius Pimentel Gomes

*/

#ifndef HEAP_H
#define HEAP_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Heap {
  void **array;
  int size;
  int capacity;
} Heap;

Heap *createHeap(int capacity);

void minHeapify(Heap *heap, int i, bool (*isLess)(void *, void *));

void insertHeap(Heap *heap, void *node, bool (*isLess)(void *, void *));

void *extractMin(Heap *heap, bool (*isLess)(void *, void *));

void freeHeap(Heap *heap, void (*freeKey)(void *));

#endif
