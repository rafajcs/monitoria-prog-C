/*
 * Modulo 2: Algoritmos de Ordenacao (O(n^2) e O(n log n))
 *
 * Compilacao (Windows/MinGW):
 *   gcc -std=c11 -Wall -Wextra 02_ordenacao.c -o 02_ordenacao
 * Compilacao (Linux/WSL com sanitizers):
 *   gcc -std=c11 -Wall -Wextra -fsanitize=address,undefined 02_ordenacao.c -o 02_ordenacao
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Helpers prontos para validar os algoritmos de ordenacao */
static int checkSorted(const int* arr, int size) {
    for (int i = 0; i + 1 < size; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

static int checkEqual(const int* a, const int* b, int size) {
    for (int i = 0; i < size; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

/* ======================== NIVEL 1: O(n^2) ======================== */

/*
 * Ordena o vetor 'arr' de tamanho 'size' em ordem nao decrescente usando Bubble Sort.
 * Casos de borda: deve tratar corretamente arr == NULL ou size <= 1 sem acessar memoria invalida.
 */
void arrBubbleSort(int* arr, int size) {
    // TODO
    (void)arr;
    (void)size;
}

/*
 * Ordena o vetor 'arr' de tamanho 'size' em ordem nao decrescente usando Selection Sort.
 * Casos de borda: deve tratar corretamente arr == NULL ou size <= 1.
 */
void arrSelectionSort(int* arr, int size) {
    // TODO
    (void)arr;
    (void)size;
}

/*
 * Ordena o vetor 'arr' de tamanho 'size' em ordem nao decrescente usando Insertion Sort.
 * Casos de borda: deve tratar corretamente arr == NULL ou size <= 1.
 */
void arrInsertionSort(int* arr, int size) {
    // TODO
    (void)arr;
    (void)size;
}

/* ====================== NIVEL 2: O(n log n) ====================== */

/*
 * Ordena o vetor 'arr' de tamanho 'size' usando Merge Sort.
 * Dica: crie uma funcao auxiliar recursiva mergeSortRec(arr, left, right) e
 *       uma funcao merge(arr, left, mid, right). Lembre-se de liberar o buffer auxiliar.
 * Casos de borda: deve tratar corretamente arr == NULL ou size <= 1.
 */
void arrMergeSort(int* arr, int size) {
    // TODO
    (void)arr;
    (void)size;
}

/*
 * Ordena o vetor 'arr' de tamanho 'size' usando Heap Sort (max-heap in-place).
 * Dica: crie uma funcao auxiliar heapify(arr, n, i).
 * Casos de borda: deve tratar corretamente arr == NULL ou size <= 1.
 */
void arrHeapSort(int* arr, int size) {
    // TODO
    (void)arr;
    (void)size;
}

/*
 * Ordena o vetor 'arr' de tamanho 'size' usando Quick Sort.
 * Atencao a assinatura publica: arrQuickSort(int* arr, int size) recebe apenas
 * o vetor e seu tamanho, e deve delegar para quickSortRec(int* arr, int low, int high).
 * Casos de borda: deve tratar corretamente arr == NULL ou size <= 1 e elementos repetidos.
 */
void arrQuickSort(int* arr, int size) {
    // TODO
    (void)arr;
    (void)size;
}

/* ============================ BATERIA DE TESTES ============================ */

typedef void (*sort_fn_t)(int*, int);

static void testSort(sort_fn_t sortFn, const char* name) {
    /* 1. Vetor vazio (size == 0) e NULL */
    sortFn(NULL, 0);

    /* 2. Vetor unitario (size == 1) */
    int v1[] = {7};
    sortFn(v1, 1);
    assert(v1[0] == 7);

    /* 3. Vetor ja ordenado */
    int v_ord[] = {1, 2, 3, 4, 5, 6};
    int exp_ord[] = {1, 2, 3, 4, 5, 6};
    sortFn(v_ord, 6);
    assert(checkEqual(v_ord, exp_ord, 6));

    /* 4. Vetor em ordem reversa */
    int v_rev[] = {9, 7, 5, 3, 1, -2};
    int exp_rev[] = {-2, 1, 3, 5, 7, 9};
    sortFn(v_rev, 6);
    assert(checkEqual(v_rev, exp_rev, 6));

    /* 5. Elementos repetidos e negativos */
    int v_rep[] = {4, 2, 4, 1, 2, 4, 0, -1, 0};
    int exp_rep[] = {-1, 0, 0, 1, 2, 2, 4, 4, 4};
    sortFn(v_rep, 9);
    assert(checkEqual(v_rep, exp_rep, 9));

    /* 6. Vetor aleatorio deterministico (n = 50) */
    int v_rand[50];
    srand(42);
    for (int i = 0; i < 50; i++) {
        v_rand[i] = rand() % 25; /* forca repeticoes */
    }
    sortFn(v_rand, 50);
    assert(checkSorted(v_rand, 50) == 1);

    printf("[OK] %s passou em todos os casos!\n", name);
}

int main(void) {
    testSort(arrBubbleSort, "arrBubbleSort");
    testSort(arrSelectionSort, "arrSelectionSort");
    testSort(arrInsertionSort, "arrInsertionSort");
    testSort(arrMergeSort, "arrMergeSort");
    testSort(arrHeapSort, "arrHeapSort");
    testSort(arrQuickSort, "arrQuickSort");

    printf("Todos os testes do Modulo 2 passaram!\n");
    return 0;
}
