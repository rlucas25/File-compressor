/*
    STUDENTS
Dennis Francisco Guimarães de Oliveira Baracho
Heitor Santos Maia
Lucas Rebouças Almeida
Marcos Vinícius Pimentel Gomes

*/

#include "Heap.h"

Heap *createHeap(int capacity) {
  if (capacity <= 0) {
    printf("Error: Heap capacity must be greater than zero\n");
    return NULL;
  }

  Heap *heap = (Heap *)malloc(sizeof(Heap));
  if (!heap) {
    return NULL;
  }

  heap->array = malloc(capacity * sizeof(void *));
  if (!heap->array) {
    free(heap);
    return NULL;
  }

  heap->size = 0;
  heap->capacity = capacity;
  return heap;
}

void minHeapify(Heap *heap, int i, bool (*isLess)(void *, void *)) {
  if (!heap || !heap->array || i < 0 || i >= heap->size)
    return;

  int left = 2 * i + 1;
  int right = 2 * i + 2;
  int smallest;

  if (left < heap->size && isLess(heap->array[left], heap->array[i])) {
    smallest = left;
  } else {
    smallest = i;
  }

  if (right < heap->size && isLess(heap->array[right], heap->array[smallest])) {
    smallest = right;
  }

  if (smallest != i) {
    void *temp = heap->array[i];
    heap->array[i] = heap->array[smallest];
    heap->array[smallest] = temp;
    minHeapify(heap, smallest, isLess);
  }
}

void insertHeap(Heap *heap, void *node, bool (*isLess)(void *, void *)) {
  if (!heap || !heap->array || !node) {
    printf("Error: Heap, array, or node is null\n");
    return;
  }
  if (heap->size == heap->capacity) {
    printf("Error: Heap is full\n");
    return;
  }

  heap->size++;
  int i = heap->size - 1;
  heap->array[i] = node;

  while (i > 0 && isLess(heap->array[i], heap->array[(i - 1) / 2])) {
    void *temp = heap->array[i];
    heap->array[i] = heap->array[(i - 1) / 2];
    heap->array[(i - 1) / 2] = temp;
    i = (i - 1) / 2;
  }
}

void *extractMin(Heap *heap, bool (*isLess)(void *, void *)) {
  if (!heap)
    return NULL;
  if (heap->size < 1) {
    printf("Error: Invalid heap size\n");
    return NULL;
  }

  void *min = heap->array[0];
  heap->array[0] = heap->array[heap->size - 1];
  heap->size--;

  minHeapify(heap, 0, isLess);
  return min;
}

void freeHeap(Heap *heap, void (*freeKey)(void *)) {
  if (!heap)
    return;

  if (freeKey) {
    for (int i = 0; i < heap->size; i++) {
      freeKey(heap->array[i]);
    }
  }

  free(heap->array);
  free(heap);
}
