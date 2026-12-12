#include <stdio.h>
#include <stdlib.h>

#define OK 0
#define MALLOC_ERROR 1
#define ZERO_DET 2
#define INPUT_ERROR 3

void flush_line() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int matrix_init(size_t rows, size_t cols, int ** ptrptr) {
    *ptrptr = malloc(rows * cols * sizeof(int));
    if (*ptrptr == NULL) return MALLOC_ERROR;
    return OK;
}

int char_matrix_init(size_t rows, size_t cols, char ** ptrptr) {
    *ptrptr = malloc(rows * cols);
    if (*ptrptr == NULL) return MALLOC_ERROR;
    return OK;
}

int ull_matrix_init(size_t rows, size_t cols, unsigned long long ** ptrptr) {
    *ptrptr = malloc(rows * cols * sizeof(unsigned long long));
    if (*ptrptr == NULL) return MALLOC_ERROR;
    return OK;
}

void swap(int * a, int * b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void swap_rows(int * matrix, size_t n, size_t row1, size_t row2) {
    for (size_t i = 0; i < n; i++) {
        swap((matrix + n * row1 + i), (matrix + n * row2 + i));
    }
}

int gauss(int * matrix, size_t n, int *res) {  
    for (size_t i = 0; i < n; i++) {

        size_t piv = i;
        while (piv < n && matrix[piv*(n+1) + i] == 0) piv++;
        if (piv == n) return ZERO_DET; 
        if (piv != i) swap_rows(matrix, n + 1, i, piv);

        int d = matrix[i*(n+1) + i];
        for (size_t j = i; j <= n; j++)
            matrix[i*(n+1) + j] /= d;

        for (size_t r = 0; r < n; r++) {
            if (r == i) continue;
            int f = matrix[r*(n+1) + i];
            for (size_t j = i; j <= n; j++)
                matrix[r*(n+1) + j] -= f * matrix[i*(n+1) + j];
        }
    }
    for (size_t i = 0; i < n; i++)
        res[i] = matrix[i*(n+1) + n];
    return OK;
}

int first_task() {
    int n;
    while (1) {
        printf("enter n: ");
        if (scanf("%d", &n) != 1 || n < 1) {
            printf("n should be natural number\n");
            flush_line();
        }
        else {flush_line(); break;}
    }
    int * matrix;
    int res = matrix_init(n, n + 1, &matrix);
    if (res == MALLOC_ERROR) return MALLOC_ERROR;
    for (size_t i = 0; i < n; i++) {
        for (size_t j = 0; j < n + 1; j++) {
            if (scanf("%d", matrix + i * (n + 1) + j) != 1) {
                flush_line();
                free(matrix);
                return INPUT_ERROR;
            }
        }
    }
    flush_line();
    int * res_matrix;
    res = matrix_init(1, n, &res_matrix);
    if (res == MALLOC_ERROR) {
        free(matrix);
        return MALLOC_ERROR;
    }
    res = gauss(matrix, n, res_matrix);
    if (res == ZERO_DET) {
        printf("zero det\n");
        free(matrix);
        free(res_matrix);
        return OK;
    }
    for (size_t i = 0; i < n; i++) printf("%d ", res_matrix[i]);
    free(matrix);
    free(res_matrix);
    return OK;
    
}

void print_dia(char * char_matrix, unsigned long long * count_matrix, size_t n, unsigned long long measure, size_t m) {
    for (size_t i = 0; i < n; i++) {
        printf("%c ", char_matrix[i]);
        size_t a = count_matrix[i] * m / measure;
        for (size_t j = 0; j < a; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int second_task() {
    size_t n;
    while (1) {
        printf("input n: ");
        if (scanf("%zu", &n) != 1) {
            printf("n should be natural number\n");
            flush_line();
        }
        else {
            flush_line();
            break;
        }
    }
    char * char_matrix;
    unsigned long long * count_matrix;

    int res = char_matrix_init(1, n, &char_matrix);
    if (res == MALLOC_ERROR) {
        return MALLOC_ERROR;
    }
    res = ull_matrix_init(1, n, &count_matrix);
    if (res == MALLOC_ERROR) {
        free(char_matrix);
        return MALLOC_ERROR;
    }
    unsigned long long max = 0;
    unsigned long long sum = 0;
    printf("enter matrix: ");
    for (size_t i = 0; i < n; i++) {
        if (scanf(" %c", char_matrix + i) != 1) {free(char_matrix); free(count_matrix); return INPUT_ERROR;}
        if (scanf("%zu", count_matrix + i) != 1) {free(char_matrix); free(count_matrix); return INPUT_ERROR;}
        if (count_matrix[i] > max) max = count_matrix[i];
        sum += count_matrix[i];
    }

    print_dia(char_matrix, count_matrix, n, max, 20);
    printf("\n");
    print_dia(char_matrix, count_matrix, n, sum, 50);
    free(char_matrix); free(count_matrix); return OK;
}

int main() {
    int res;
    // res = first_task();
    // if (res == MALLOC_ERROR) printf("malloc error");

    res = second_task();
    if (res == MALLOC_ERROR) printf("malloc error");
    if (res == INPUT_ERROR) printf("input error");
    return OK;
}