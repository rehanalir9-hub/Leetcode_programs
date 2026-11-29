/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c,
                    int* returnSize, int** returnColumnSizes) {
    int m = matSize;
    int n = matColSize[0];

    // If reshape is not possible, return the original matrix (as a copy)
    int rows = (m * n == r * c) ? r : m;
    int cols = (m * n == r * c) ? c : n;

    int** result = (int**)malloc(rows * sizeof(int*));
    *returnColumnSizes = (int*)malloc(rows * sizeof(int));

    for (int i = 0; i < rows; i++) {
        result[i] = (int*)malloc(cols * sizeof(int));
        (*returnColumnSizes)[i] = cols;
    }

    for (int k = 0; k < m * n; k++) {
        // Flatten index k -> (row, col) in both matrices
        result[k / cols][k % cols] = mat[k / n][k % n];
    }

    *returnSize = rows;
    return result;
}