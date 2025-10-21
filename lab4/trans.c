/*
 * CSE 351 Lab 4 (Caches and Cache-Friendly Code)
 * Part 2 - Optimizing Matrix Transpose
 *
 * Name(s):  Joseph Paris
 * NetID(s): jparis
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[M][N], int B[N][M]);
 * and compute B = A^T.
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1 KiB direct mapped cache with a block size of 32 bytes.
 */

#include <stdio.h>
#include "support/cachelab.h"

int is_transpose(int M, int N, int A[M][N], int B[N][M]);


/*
 * transpose_submit - This is the transpose function that you will be graded
 *     on. Do not change the description string "Transpose submission", as the
 *     driver searches for that string to identify the transpose function to be
 *     graded.
 */
#define BLOCK_SIZE 8
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[M][N], int B[N][M]) {
  if(M == 64){
    // for 64x64
    int i, j, k, l;
    int tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7;
    for (i = 0; i < M; i += BLOCK_SIZE) {
        for (j = 0; j < N; j += BLOCK_SIZE) {
            if (i != j) {
                //write left first 4x8
                for (k = 0; k < 4; ++k) {
                    tmp0 = A[i + k][j + 0];
                    tmp1 = A[i + k][j + 1];
                    tmp2 = A[i + k][j + 2];
                    tmp3 = A[i + k][j + 3];
                    tmp4 = A[i + k][j + 4];
                    tmp5 = A[i + k][j + 5];
                    tmp6 = A[i + k][j + 6];
                    tmp7 = A[i + k][j + 7];

                    B[j + 0][i + k] = tmp0;
                    B[j + 1][i + k] = tmp1;
                    B[j + 2][i + k] = tmp2;
                    B[j + 3][i + k] = tmp3;
                    B[j + 0][i + k + 4] = tmp4;
                    B[j + 1][i + k + 4] = tmp5;
                    B[j + 2][i + k + 4] = tmp6;
                    B[j + 3][i + k + 4] = tmp7;
                }

                //write bottom left and swap values
                 for (k = 0; k < 4; ++k) {
                    tmp0 = A[i + 4][j + k];
                    tmp1 = A[i + 5][j + k];
                    tmp2 = A[i + 6][j + k];
                    tmp3 = A[i + 7][j + k];

                    tmp4 = B[j + k][i + 4];
                    tmp5 = B[j + k][i + 5];
                    tmp6 = B[j + k][i + 6];
                    tmp7 = B[j + k][i + 7];

                    B[j + k][i + 4] = tmp0;
                    B[j + k][i + 5] = tmp1;
                    B[j + k][i + 6] = tmp2;
                    B[j + k][i + 7] = tmp3;

                    B[j + k + 4][i + 0] = tmp4;
                    B[j + k + 4][i + 1] = tmp5;
                    B[j + k + 4][i + 2] = tmp6;
                    B[j + k + 4][i + 3] = tmp7;
                }
                //write bottom right
                for (k = 4; k < 8; ++k) {
                    tmp0 = A[i + k][j + 4];
                    tmp1 = A[i + k][j + 5];
                    tmp2 = A[i + k][j + 6];
                    tmp3 = A[i + k][j + 7];

                    B[j + 4][i + k] = tmp0;
                    B[j + 5][i + k] = tmp1;
                    B[j + 6][i + k] = tmp2;
                    B[j + 7][i + k] = tmp3;
                }
            } else {
                // Diagonal blocks
                for (k = 0; k < BLOCK_SIZE; ++k) {
                    for (l = 0; l < BLOCK_SIZE; ++l) {
                        if (i + k < M && j + l < N && k != l) {
                            B[j + l][i + k] = A[i + k][j + l];
                        }
                    }
                }
                for (k = 0; k < BLOCK_SIZE && i + k < M && j + k < N; ++k) {
                    B[j + k][i + k] = A[i + k][j + k];
                }
            }
        }
    }

  } else{
    //for 32x32
    int i, j, ii, jj, tmp;

    for (i = 0; i < M; i += BLOCK_SIZE) {
        for (j = 0; j < N; j += BLOCK_SIZE) {
            for (ii = i; ii < i + BLOCK_SIZE && ii < M; ++ii) {
                for (jj = j; jj < j + BLOCK_SIZE && jj < N; ++jj) {
                    if (ii != jj) {
                        B[jj][ii] = A[ii][jj];
                    }
                }
                //Diagonal handling
                if (i == j) {
                    tmp = A[ii][ii];
                    B[ii][ii] = tmp;
                }
            }
        }
    }
  }
}


// You can define additional transpose functions below. We've defined a simple
// one below to help you get started.

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[M][N], int B[N][M]) {
    int i, j, tmp;

    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

char trans_64x64_desc[] = "64x64 specific";
void trans_64x64(int M, int N, int A[M][N], int B[M][N]) {
    int i, j, ii, jj, temp0, temp1, temp2, temp3, temp4, temp5, temp6, temp7;

    for (i = 0; i < M; i += 8) {
        for (j = 0; j < N; j += 8) {
            if (i != j) {
                for (ii = 0; ii < 8; ++ii) {
                    temp0 = A[i + ii][j + 0];
                    temp1 = A[i + ii][j + 1];
                    temp2 = A[i + ii][j + 2];
                    temp3 = A[i + ii][j + 3];
                    temp4 = A[i + ii][j + 4];
                    temp5 = A[i + ii][j + 5];
                    temp6 = A[i + ii][j + 6];
                    temp7 = A[i + ii][j + 7];

                    B[j + 0][i + ii] = temp0;
                    B[j + 1][i + ii] = temp1;
                    B[j + 2][i + ii] = temp2;
                    B[j + 3][i + ii] = temp3;
                    B[j + 4][i + ii] = temp4;
                    B[j + 5][i + ii] = temp5;
                    B[j + 6][i + ii] = temp6;
                    B[j + 7][i + ii] = temp7;
                }
            } else {
                // Diagonal block — write to temporary buffer to avoid conflict
                for (ii = 0; ii < 8; ++ii) {
                    for (jj = 0; jj < 8; ++jj) {
                        if (ii != jj) {
                            B[j + jj][i + ii] = A[i + ii][j + jj];
                        }
                    }
                }
                // Now handle diagonal elements (ii == jj) — last
                for (ii = 0; ii < 8; ++ii) {
                    temp0 = A[i + ii][j + ii];
                    B[j + ii][i + ii] = temp0;
                }
            }
        }
    }
}

char trans_642_desc[] = "Trans 64 attemmpt 2";
void trans_642(int M, int N, int A[M][N], int B[N][M]) {
    int i, j, ii, jj, tmp;

    for (i = 0; i < M; i += BLOCK_SIZE) {
        for (j = 0; j < N; j += BLOCK_SIZE) {
            if (i != j) {
                // Non-diagonal blocks
                for (ii = i; ii < i + BLOCK_SIZE && ii < M; ++ii) {
                    for (jj = j; jj < j + BLOCK_SIZE && jj < N; ++jj) {
                        B[jj][ii] = A[ii][jj];
                    }
                }
            } else {
                // Diagonal blocks — avoid conflict misses
                for (ii = i; ii < i + BLOCK_SIZE && ii < M; ++ii) {
                    for (jj = j; jj < j + BLOCK_SIZE && jj < N; ++jj) {
                        if (ii != jj) {
                            B[jj][ii] = A[ii][jj];
                        }
                    }
                }
                for (ii = i; ii < i + BLOCK_SIZE && ii < M; ++ii) {
                    tmp = A[ii][ii];
                    B[ii][ii] = tmp;
                }
            }
        }
    }
}






/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions() {
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);
    //registerTransFunction(trans_64x64, trans_64x64_desc);
    //registerTransFunction(trans_642, trans_642_desc);

}


/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[M][N], int B[N][M]) {
    int i, j;

    for (i = 0; i < M; i++) {
        for (j = 0; j < N; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}
