# Makefile to generate matrices, compile and run the C program with and without vectorization

CC = gcc
VECTORIZATION_FLAGS = -O3 -march=native -ftree-vectorize -ffast-math -funroll-loops
GENERIC_FLAGS = -O3 -fno-tree-vectorize
MATRIX_SIZE ?= 1024
TILE_SIZE ?= 256

.PHONY: all 
all: clean check generate generic run_generic vectorize run_vectorize

#check if Tile size is a divisor of Matrix size
check:
	@echo "Matrix Size: $(MATRIX_SIZE), Tile Size: $(TILE_SIZE)"
	@if [ $$(expr $(MATRIX_SIZE) % $(TILE_SIZE)) -eq 0 ]; then \
		echo "Tile size is a divisor of matrix size"; \
	else \
		echo "Error: Tile size is not a divisor of matrix size"; \
		exit 1; \
	fi

generate: mat_gen.py
	@python3 mat_gen.py $(MATRIX_SIZE)

generic: main.c
	@echo " "
	@echo "Compiling without vectorization"
	@$(CC) $(GENERIC_FLAGS) -DTILE=$(TILE_SIZE) -DN=$(MATRIX_SIZE) -o main_generic main.c

run_generic: generic
	@./main_generic

vectorize: main.c
	@echo " "
	@echo "Compiling with vectorization"
	@$(CC) $(VECTORIZATION_FLAGS) -DTILE=$(TILE_SIZE) -DN=$(MATRIX_SIZE) -o main_vectorized main.c

run_vectorize: vectorize
	@./main_vectorized

clean:
	@rm -f main_generic main_vectorized A.txt B.txt C.txt