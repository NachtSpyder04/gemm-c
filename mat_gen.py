import numpy as np
import sys

def generate_matrices(N):
    A = np.random.rand(N, N)
    np.savetxt('A.txt', A, fmt='%.12f')

    B = np.random.rand(N, N)
    np.savetxt('B.txt', B, fmt='%.12f')

    C = np.matmul(A, B)
    np.savetxt('C.txt', C, fmt='%.12f')

if __name__ == "__main__":
    if len(sys.argv) > 1:
        N = int(sys.argv[1])
    else:
        N = 1024  

    print(f"Generating matrices of size {N}x{N}")
    generate_matrices(N)