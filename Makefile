CFLAGS=-O0 -std=c11 -Wall -Werror -Wextra -Wno-sign-compare -Wno-unused-parameter -Wno-unused-variable -Wshadow -fsanitize=address,undefined,leak 
CLIBS=-lm
LDFLAGS = -fsanitize=address,undefined,leak
EXECUTABLE=Huffman.exe

all: $(EXECUTABLE)

$(EXECUTABLE): main.o Huffman.o Heap.o
	@gcc main.o Huffman.o Heap.o $(CLIBS) $(LDFLAGS) $(PKG) -o $(EXECUTABLE)
	@echo "Compilation completed successfully!"

main.o: main.c
	@gcc $(CFLAGS) $(PKG) -c main.c


Huffman.o: Huffman.c
	@gcc $(CFLAGS) $(PKG) -c Huffman.c


Heap.o: Heap.c
	@gcc $(CFLAGS) $(PKG) -c Heap.c

.PHONY: clean run

clean: 
	@rm -rf *.o $(EXECUTABLE)
	@echo "Directory cleaned!"
	
run: $(EXECUTABLE)
	@echo "Running the program..."
	@ASAN_OPTIONS=detect_leaks=1 LSAN_OPTIONS=suppressions=gtk.supp:print_suppressions=0 ./$(EXECUTABLE)
