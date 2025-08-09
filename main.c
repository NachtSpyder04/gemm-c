#include "stdio.h"
#include "stdlib.h"
#include "math.h"
#include "time.h" 

#ifndef N
#define N 1024
#endif

#ifndef TILE
#define TILE 256
#endif

double A[N*N];
double B[N*N];
double C[N*N] = {0.0};

// Read Matrices from files
void read_matrix_A() {
    FILE *file = fopen("A.txt", "r");
    if (file == NULL) {
        perror("Error opening file A.txt");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (fscanf(file, "%lf", &A[i*N + j]) != 1) {
                perror("Error reading matrix A");
                fclose(file);
                exit(EXIT_FAILURE);
            }
            
        }
    }
    fclose(file);
}

void read_matrix_B() {
    FILE *file = fopen("B.txt", "r");
    if (file == NULL) {
        perror("Error opening file B.txt");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (fscanf(file, "%lf", &B[i*N + j]) != 1) {
                perror("Error reading matrix B");
                fclose(file);
                exit(EXIT_FAILURE);
            }
            
        }
    }
    fclose(file);
}

void compare_C() {
    FILE *file = fopen("C.txt", "r");
    if (file == NULL) {
        perror("Error opening file C.txt");
        exit(EXIT_FAILURE);
    }
    double temp;
    double epsilon = 1e-9; // Tolerance for floating point comparison
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (fscanf(file, "%lf", &temp) != 1) {
                perror("Error reading matrix C");
                fclose(file);
                exit(EXIT_FAILURE);
            }
            if (fabs(C[i*N + j] - temp) > epsilon) {
                printf("Mismatch at C[%d][%d]: expected %lf, got %lf\n", i, j, temp, C[i*N + j]);
                fclose(file);
                return;
            }
        }
    }
    printf("Matrix C matches with C.txt\n");
    fclose(file);
}
// Naive Matrix multiplication
void naive_matrix_multiply() {

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            C[i*N + j] = 0.0;
            for (int k = 0; k < N; k++) {
                C[i*N + j] += A[i*N + k] * B[k*N + j];
            }
        }
    }
}

// Tiled Matrix multiplication
void loop_tiling() {

    for (int i_tile = 0; i_tile < N; i_tile += TILE) {
        for (int j_tile = 0; j_tile < N; j_tile += TILE) {
            for (int k_tile = 0; k_tile < N; k_tile += TILE) {

                // Multiply tiles
                for (int i = i_tile; i < i_tile + TILE && i < N; i++) {
                    for (int k = k_tile; k < k_tile + TILE && k < N; k++) {
                        double a_ik = A[i*N + k];
                        for (int j = j_tile; j < j_tile + TILE && j < N; j++) {
                            C[i*N + j] += a_ik * B[k*N + j];
                        }
                    }
                }

            }
        }
    }
}


int main() {
    
    printf("Matrix multiplication using Naive and Tiled methods\n");
    printf("Matrix size: %d x %d\n", N, N);
    read_matrix_A();
    read_matrix_B();

    // Naive Matrix multiplication
    printf("Starting naive matrix multiplication...\n");
    clock_t start_naive = clock();
    naive_matrix_multiply();
    clock_t end_naive = clock();
    double time_spent_naive = (double)(end_naive - start_naive) / CLOCKS_PER_SEC;
    //compare C with C.txt to verify correctness, comment out if not needed
    compare_C();
    printf("Time taken for %d x %d naive matrix multiplication: %f seconds\n", N, N, time_spent_naive);
    double gflops_naive = (2.0 * N * N * N) / (time_spent_naive * 1e9);
    printf("Naive GFLOPS: %.2f\n", gflops_naive);
    // Reset C for tiled multiplication
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            C[i*N + j] = 0.0;
        }
    }

    // Tiled Matrix multiplication 
    printf("Starting tiled matrix multiplication with tile size %d...\n", TILE);
    clock_t start_tiled = clock();
    loop_tiling();
    clock_t end_tiled = clock();
    double time_spent_tiled = (double)(end_tiled - start_tiled) / CLOCKS_PER_SEC;
    //compare C with C.txt to verify correctness, comment out if not needed
    compare_C();
    printf("Time taken for %d x %d tiled matrix multiplication with Tile size %d: %f seconds\n", N, N, TILE, time_spent_tiled);
    double gflops_tiled = (2.0 * N * N * N) / (time_spent_tiled * 1e9);
    printf("Tiled GFLOPS: %.2f\n", gflops_tiled);

    return 0;
}