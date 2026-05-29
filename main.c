/*
    STUDENTS
Dennis Francisco Guimarães de Oliveira Baracho
Heitor Santos Maia
Lucas Rebouças Almeida
Marcos Vinícius Pimentel Gomes

*/

#include "Heap.h"
#include "Huffman.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  int menu;
  char inputCompress[256], outputCompress[256], inputDecompress[256],
      outputDecompress[256];
  char inputExtension[10] = {0};

  Tree *tree = NULL;

  do {
    printf("\nOptions Menu:\n"
           "1. Compress a file\n"
           "2. Count character occurrences in the text file\n"
           "3. Print the Huffman tree for the text file\n"
           "4. Decompress a file\n"
           "5. Exit\n");

    if (scanf("%d", &menu) != 1) {
      int ch;
      while ((ch = getchar()) != '\n' && ch != EOF) {
      }
      menu = 0;
    }

    switch (menu) {

    case 1:
      printf("Enter the name of the file to compress: ");
      if (scanf("%255s", inputCompress) != 1)
        break;

      memset(inputExtension, 0, sizeof(inputExtension));
      char *extension = strrchr(inputCompress, '.');
      if (extension != NULL) {
        strncpy(inputExtension, extension, 9);
      }

      printf("Enter the output filename: ");
      if (scanf("%250s", outputCompress) != 1)
        break;

      if (tree != NULL) {
        freeTree(tree);
      }

      tree = compress(inputExtension, inputCompress, outputCompress);
      break;

    case 2:
      if (tree == NULL) {
        printf("\n\tNo Huffman tree has been created yet. Please compress a "
               "file first.\n");
        break;
      }

      printf("\tASCII CODE\tCHARACTER\tFREQUENCY\n");

      for (int i = 0; i < 256; i++) {
        if (tree->frequencyTable[i] > 0) {
          printf("\t   %d\t\t   %s\t\t   %d\t\n", i, ascii[i],
                 tree->frequencyTable[i]);
        }
      }
      break;

    case 3:
      if (tree == NULL) {
        printf("\n\tNo Huffman tree has been created yet. Please compress a "
               "file first.\n");
        break;
      }
      printTree(tree->root);
      break;

    case 4:
      printf("Enter the name of the file to decompress (example.huf): ");
      if (scanf("%255s", inputDecompress) != 1)
        break;

      if (strlen(inputDecompress) < 4 ||
          strcmp(inputDecompress + strlen(inputDecompress) - 4, ".huf") != 0) {
        printf("\n\tError: The file must have the .huf extension\n");
        break;
      }

      printf("Enter the output filename: ");
      if (scanf("%250s", outputDecompress) != 1)
        break;

      printf("\n\tDecompressing file %s\n", inputDecompress);
      freeTree(tree);
      tree = decompress(inputDecompress, outputDecompress);
      break;

    case 5:
      printf("\n\tExiting program!\n");
      freeTree(tree);
      return 0;

    default:
      printf("\n\tInvalid option! Please choose an option between 1 and 5.\n");
      break;
    }
  } while (menu != 5);

  return 0;
}
