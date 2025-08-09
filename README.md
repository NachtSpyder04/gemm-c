# General Matrix Multiplication 

GEMM-C is a C program that implements matrix multiplication (A x B = C) for square matrices using naive and cache-aware (e.g., loop tiling/blocking) approaches with and without compiler-level vectorization.

This setup helps compare the performance impact of vectorization and tiling techniques in C.

## Instructions 
To compile and run everything (matrix generation + both versions):

```sh 
make
```
This executes following steps:- 
- clean : Removes previous binaries and matrix files
- generate : Runs `mat_gen.py` to generate `A.txt` and `B.txt` (files containing matrices)
- generic : Compiles `main.c` without vectorization 
- run_generic : Runs non-vectorized binary 
- vectorize : Compiles `main.c` with vectorization 
- run_vectorize : Runs vectorized binary  

## Custom Parameters 

Default Matrix Size is 1024 and Tile size for loop tiling is 256. You can override matrix and tile size using environment variables: 

```sh 
make MATRIX_SIZE=2048 TILE_SIZE=512
```

## Sample Output 

For 1024x1024 with Tile size of 256 - 
![1024-256](assets/1024-256.png)

For 2048x2048 with Tile size of 512 - 
![2048-512](assets/2048-512.png)