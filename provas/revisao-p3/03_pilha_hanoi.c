/*
 * Modulo 3: Pilhas (LIFO) e Recursao (Torres de Hanoi)
 *
 * Compilacao (Windows/MinGW):
 *   gcc -std=c11 -Wall -Wextra 03_pilha_hanoi.c -o 03_pilha_hanoi
 * Compilacao (Linux/WSL com sanitizers):
 *   gcc -std=c11 -Wall -Wextra -fsanitize=address,undefined 03_pilha_hanoi.c -o 03_pilha_hanoi
 */

#include <assert.h>
#include <stdio.h>

#define STACK_MAX 8
#define ERR_STACK_OK 0
#define ERR_STACK_OVERFLOW -1
#define ERR_STACK_UNDERFLOW -2

typedef struct {
    int data[STACK_MAX];
    int top; /* -1 quando a pilha esta vazia */
} stack_t;

/*
 * Inicializa a pilha definindo top = -1.
 * Caso de borda: ignore se s == NULL.
 */
void stackInit(stack_t* s) {
    // TODO
    (void)s;
}

/*
 * Retorna 1 se a pilha estiver vazia (top == -1) ou s == NULL; 0 caso contrario.
 */
int stackIsEmpty(const stack_t* s) {
    // TODO
    (void)s;
    return 0;
}

/*
 * Retorna a quantidade atual de elementos na pilha (top + 1), ou 0 se s == NULL.
 */
int stackHeight(const stack_t* s) {
    // TODO
    (void)s;
    return 0;
}

/*
 * Imprime os elementos da pilha (da base ao topo ou topo a base, de forma legivel).
 * Caso de borda: trate pilha vazia sem erro.
 */
void stackPrint(const stack_t* s) {
    // TODO
    (void)s;
}

/*
 * Empilha 'val' no topo da pilha 's'.
 * Retorno:
 * - ERR_STACK_OVERFLOW se a pilha ja estiver cheia (top == STACK_MAX - 1) ou s == NULL.
 * - ERR_STACK_OK em caso de sucesso.
 */
int stackPush(stack_t* s, int val) {
    // TODO
    (void)s;
    (void)val;
    return ERR_STACK_OVERFLOW;
}

/*
 * Desempilha o elemento do topo de 's' e armazena em *val (se val != NULL).
 * Retorno:
 * - ERR_STACK_UNDERFLOW se a pilha estiver vazia ou s == NULL.
 * - ERR_STACK_OK em caso de sucesso.
 */
int stackPop(stack_t* s, int* val) {
    // TODO
    (void)s;
    (void)val;
    return ERR_STACK_UNDERFLOW;
}

/*
 * Move o elemento do topo da pilha 'src' para o topo da pilha 'dst'.
 * Restricoes e pegadinhas:
 * - Se src estiver vazia, retorne ERR_STACK_UNDERFLOW sem alterar dst.
 * - Se dst estiver cheia (top == STACK_MAX - 1), retorne ERR_STACK_OVERFLOW
 *   SEM remover o elemento de src!
 * - Em caso de sucesso, retorna ERR_STACK_OK.
 */
int stackMove(stack_t* src, stack_t* dst) {
    // TODO
    (void)src;
    (void)dst;
    return ERR_STACK_UNDERFLOW;
}

/*
 * Resolve recursivamente as Torres de Hanoi movendo 'ndisks' discos do topo de 'src'
 * para 'dst', usando 'aux' como pino auxiliar e utilizando stackMove() para mover discos.
 * Caso de borda: se ndisks <= 0, nao faz nada.
 * Invariante: em nenhum momento um disco de valor maior pode ficar sobre um menor.
 */
void hanoi(stack_t* src, stack_t* dst, stack_t* aux, int ndisks) {
    // TODO
    (void)src;
    (void)dst;
    (void)aux;
    (void)ndisks;
}

/* ============================ BATERIA DE TESTES ============================ */

static void assertHanoiInvariant(const stack_t* s) {
    for (int i = 0; i + 1 <= s->top; i++) {
        /* Base (indice 0) deve ter discos maiores; topo valores menores */
        assert(s->data[i] > s->data[i + 1]);
    }
}

static void test_fase1_pilha(void) {
    stack_t s, d;
    int val = -999;

    stackInit(&s);
    stackInit(&d);

    assert(stackIsEmpty(&s) == 1);
    assert(stackHeight(&s) == 0);
    assert(stackPop(&s, &val) == ERR_STACK_UNDERFLOW);

    /* Preenche ate STACK_MAX */
    for (int i = 0; i < STACK_MAX; i++) {
        assert(stackPush(&s, (i + 1) * 10) == ERR_STACK_OK);
        assert(stackHeight(&s) == i + 1);
    }
    assert(stackIsEmpty(&s) == 0);

    /* Overflow ao tentar inserir alem de STACK_MAX */
    assert(stackPush(&s, 999) == ERR_STACK_OVERFLOW);
    assert(stackHeight(&s) == STACK_MAX);

    /* stackMove com src vazia deve retornar underflow */
    assert(stackMove(&d, &s) == ERR_STACK_UNDERFLOW);

    /* Preenche d completamente para testar stackMove com dst cheia */
    for (int i = 0; i < STACK_MAX; i++) {
        assert(stackPush(&d, i) == ERR_STACK_OK);
    }
    assert(stackMove(&s, &d) == ERR_STACK_OVERFLOW);
    /* s nao pode ter perdido o elemento do topo */
    assert(stackHeight(&s) == STACK_MAX);
    assert(stackHeight(&d) == STACK_MAX);

    /* Esvazia s validando LIFO */
    for (int i = STACK_MAX - 1; i >= 0; i--) {
        assert(stackPop(&s, &val) == ERR_STACK_OK);
        assert(val == (i + 1) * 10);
    }
    assert(stackIsEmpty(&s) == 1);
    assert(stackPop(&s, &val) == ERR_STACK_UNDERFLOW);

    /* Testa stackMove valido */
    assert(stackPush(&s, 77) == ERR_STACK_OK);
    assert(stackPop(&d, &val) == ERR_STACK_OK);
    assert(stackMove(&s, &d) == ERR_STACK_OK);
    assert(stackIsEmpty(&s) == 1);
    assert(stackPop(&d, &val) == ERR_STACK_OK);
    assert(val == 77);

    printf("[OK] Fase 1: TAD Pilha (push / pop / overflow / underflow / stackMove)\n");
}

static void test_fase2_hanoi(void) {
    int tamanhos[] = {1, 3, 5};
    for (int t = 0; t < 3; t++) {
        int n = tamanhos[t];
        stack_t src, dst, aux;
        stackInit(&src);
        stackInit(&dst);
        stackInit(&aux);

        for (int disk = n; disk >= 1; disk--) {
            assert(stackPush(&src, disk) == ERR_STACK_OK);
        }
        assertHanoiInvariant(&src);

        hanoi(&src, &dst, &aux, n);

        assert(stackIsEmpty(&src) == 1);
        assert(stackIsEmpty(&aux) == 1);
        assert(stackHeight(&dst) == n);
        assertHanoiInvariant(&dst);

        for (int disk = 1; disk <= n; disk++) {
            int top_val = 0;
            assert(stackPop(&dst, &top_val) == ERR_STACK_OK);
            assert(top_val == disk);
        }
    }

    printf("[OK] Fase 2: Torres de Hanoi recursiva\n");
}

int main(void) {
    test_fase1_pilha();
    test_fase2_hanoi();

    printf("Todos os testes do Modulo 3 passaram!\n");
    return 0;
}
