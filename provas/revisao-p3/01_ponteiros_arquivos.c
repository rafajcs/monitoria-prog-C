/*
 * Modulo 1: Ponteiros Duplos, Alocacao por Referencia e Arquivos
 *
 * Compilacao (Windows/MinGW):
 *   gcc -std=c11 -Wall -Wextra 01_ponteiros_arquivos.c -o 01_ponteiros_arquivos
 * Compilacao (Linux/WSL com sanitizers):
 *   gcc -std=c11 -Wall -Wextra -fsanitize=address,undefined 01_ponteiros_arquivos.c -o 01_ponteiros_arquivos
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*
 * Gera um inteiro pseudoaleatorio no intervalo [0, m - 1].
 * Restricoes:
 * - Se m <= 0, deve retornar 0.
 * - NAO chame srand() dentro desta funcao (srand deve ser chamado uma unica vez no main).
 */
int Rand(int m) {
    // TODO
    (void)m;
    return 0;
}

/*
 * Aloca dinamicamente um vetor de 'size' inteiros em *arr e preenche com valores
 * aleatorios em [0, m - 1] usando Rand(m).
 * Restricoes e casos de borda:
 * - Se arr == NULL, nao faz nada.
 * - Se size <= 0, define *arr = NULL e retorna sem alocar.
 * - Em caso de falha do malloc, define *arr = NULL.
 * - Use (*arr)[i] para acessar os elementos (atencao a precedencia!).
 */
void arrRand(int** arr, int size, int m) {
    // TODO
    (void)arr;
    (void)size;
    (void)m;
}

/*
 * Aloca um novo vetor em *dst com 'size' inteiros e copia todos os elementos de src.
 * Restricoes e casos de borda:
 * - Se dst == NULL, nao faz nada.
 * - Se src == NULL ou size <= 0, define *dst = NULL e retorna.
 * - A copia deve ser independente (modificar *dst nao pode alterar src).
 */
void arrCopy(int* src, int** dst, int size) {
    // TODO
    (void)src;
    (void)dst;
    (void)size;
}

/*
 * Salva o vetor 'arr' de tamanho 'size' no arquivo texto 'filename'.
 * Formato do arquivo:
 * - 1a linha: valor de 'size'
 * - Linhas seguintes (ou separadas por espaco): os 'size' elementos do vetor.
 * Retorno:
 * - 0 em caso de sucesso; -1 se filename == NULL, size < 0, (size > 0 && arr == NULL) ou falha ao abrir arquivo.
 */
int arrSave(const char* filename, int* arr, int size) {
    // TODO
    (void)filename;
    (void)arr;
    (void)size;
    return -1;
}

/*
 * Carrega um vetor de inteiros a partir de um arquivo texto salvo por arrSave().
 * Formato esperado:
 * - 1o inteiro lido: tamanho (*size)
 * - Proximos (*size) inteiros: elementos do vetor alocado em *arr.
 * Restricoes e casos de borda:
 * - Se filename == NULL, arr == NULL ou size == NULL, retorna -1.
 * - Se falhar ao abrir/ler o arquivo ou tamanho lido < 0, define *arr = NULL, *size = 0 e retorna -1.
 * - Se tamanho lido == 0, define *arr = NULL, *size = 0 e retorna 0.
 * - Retorna 0 em caso de sucesso.
 */
int arrLoad(const char* filename, int** arr, int* size) {
    // TODO
    (void)filename;
    (void)arr;
    (void)size;
    return -1;
}

/*
 * Verifica se o vetor 'arr' de tamanho 'size' esta ordenado em ordem nao decrescente
 * (arr[i] <= arr[i + 1] para todo 0 <= i < size - 1).
 * Casos de borda:
 * - Vetores de tamanho 0 ou 1 sao considerados ordenados (retorna 1).
 * - Se size > 1 e arr == NULL, retorna 0.
 * Retorno: 1 se ordenado, 0 caso contrario.
 */
int arrIsSorted(int* arr, int size) {
    // TODO
    (void)arr;
    (void)size;
    return 0;
}

/*
 * Verifica se dois vetores de tamanho 'size' possuem exatamente os mesmos elementos
 * nas mesmas posicoes.
 * Casos de borda:
 * - Se size <= 0, retorna 1.
 * - Se size > 0 e (arr1 == NULL || arr2 == NULL), retorna 0.
 * Retorno: 1 se iguais, 0 caso contrario.
 */
int arrIsEqual(int* arr1, int* arr2, int size) {
    // TODO
    (void)arr1;
    (void)arr2;
    (void)size;
    return 0;
}

/* ============================ BATERIA DE TESTES ============================ */

static void test_fase1_validadores(void) {
    int vazio = 0;
    int unico[] = {42};
    int ord[] = {1, 2, 2, 5, 9};
    int nao_ord[] = {1, 3, 2, 5};
    int copia_ord[] = {1, 2, 2, 5, 9};
    int dif_ord[] = {1, 2, 3, 5, 9};

    assert(arrIsSorted(&vazio, 0) == 1);
    assert(arrIsSorted(NULL, 0) == 1);
    assert(arrIsSorted(unico, 1) == 1);
    assert(arrIsSorted(ord, 5) == 1);
    assert(arrIsSorted(nao_ord, 4) == 0);

    assert(arrIsEqual(NULL, NULL, 0) == 1);
    assert(arrIsEqual(unico, unico, 1) == 1);
    assert(arrIsEqual(ord, copia_ord, 5) == 1);
    assert(arrIsEqual(ord, dif_ord, 5) == 0);

    printf("[OK] Fase 1: validadores (arrIsSorted / arrIsEqual)\n");
}

static void test_fase2_alocacao(void) {
    int* v0 = (int*)0x1; /* sentinela para garantir que arrRand zera para size == 0 */
    arrRand(&v0, 0, 10);
    assert(v0 == NULL);

    int* v1 = NULL;
    arrRand(&v1, 1, 5);
    assert(v1 != NULL);
    assert(v1[0] >= 0 && v1[0] < 5);
    assert(arrIsSorted(v1, 1) == 1);
    free(v1);

    int* v = NULL;
    arrRand(&v, 20, 100);
    assert(v != NULL);
    int todos_iguais = 1;
    for (int i = 0; i < 20; i++) {
        assert(v[i] >= 0 && v[i] < 100);
        if (v[i] != v[0]) {
            todos_iguais = 0;
        }
    }
    /* Com srand(42) no main e m=100, nao deve repetir o mesmo numero 20 vezes */
    assert(todos_iguais == 0);

    int* copia = NULL;
    arrCopy(v, &copia, 20);
    assert(copia != NULL);
    assert(copia != v);
    assert(arrIsEqual(v, copia, 20) == 1);

    /* Garantir independencia entre src e dst */
    copia[0] = -999;
    assert(v[0] != -999);

    int* copia_vazia = (int*)0x1;
    arrCopy(v, &copia_vazia, 0);
    assert(copia_vazia == NULL);

    free(v);
    free(copia);

    printf("[OK] Fase 2: alocacao por referencia (Rand / arrRand / arrCopy)\n");
}

static void test_fase3_arquivos(void) {
    const char* tmp = "tmp_revisao_p3_arr.txt";
    int orig[] = {10, -3, 7, 7, 42};
    int* lido = NULL;
    int tam_lido = -1;

    assert(arrSave(tmp, orig, 5) == 0);
    assert(arrLoad(tmp, &lido, &tam_lido) == 0);
    assert(tam_lido == 5);
    assert(lido != NULL);
    assert(arrIsEqual(orig, lido, 5) == 1);
    free(lido);

    /* Caso de borda: vetor de tamanho 0 */
    assert(arrSave(tmp, orig, 0) == 0);
    lido = (int*)0x1;
    tam_lido = -1;
    assert(arrLoad(tmp, &lido, &tam_lido) == 0);
    assert(tam_lido == 0);
    assert(lido == NULL);

    remove(tmp);

    /* Arquivo inexistente deve falhar graciosamente */
    lido = (int*)0x1;
    tam_lido = 99;
    assert(arrLoad("arquivo_que_nao_existe_12345.txt", &lido, &tam_lido) == -1);
    assert(lido == NULL);
    assert(tam_lido == 0);

    printf("[OK] Fase 3: leitura e escrita em arquivo (arrSave / arrLoad)\n");
}

int main(void) {
    /* Regra de ouro: srand deve ser chamado uma unica vez no main, nunca em Rand() */
    srand(42);

    test_fase1_validadores();
    test_fase2_alocacao();
    test_fase3_arquivos();

    printf("Todos os testes do Modulo 1 passaram!\n");
    return 0;
}
