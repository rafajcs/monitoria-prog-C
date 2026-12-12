/*
 * Modulo 4: Filas Circulares (FIFO) e Labirinto 10x10 (BFS / DFS)
 *
 * Compilacao (Windows/MinGW):
 *   gcc -std=c11 -Wall -Wextra 04_fila_labirinto.c -o 04_fila_labirinto
 * Compilacao (Linux/WSL com sanitizers):
 *   gcc -std=c11 -Wall -Wextra -fsanitize=address,undefined 04_fila_labirinto.c -o 04_fila_labirinto
 */

#include <assert.h>
#include <stdio.h>
#include <string.h>

/* 128 >= ROWS * COLS + 1 (101), necessario para caber o labirinto 10x10 na fila */
#define QUEUE_MAX 128

typedef enum {
    ERR_QUEUE_OK = 0,
    ERR_QUEUE_OVERFLOW = -1,
    ERR_QUEUE_UNDERFLOW = -2
} queue_status_t;

typedef struct {
    int data[QUEUE_MAX];
    int front;
    int rear;
} queue_t;

#define ROWS 10
#define COLS 10
#define IN 11   /* (1, 1) -> 1 * COLS + 1 */
#define OUT 88  /* (8, 8) -> 8 * COLS + 8 */

/* Pilha auxiliar pronta para uso em dungeonSolveDFS() */
typedef struct {
    int data[ROWS * COLS];
    int top;
} dfs_stack_t;

static inline void dfsStackInit(dfs_stack_t* s) { s->top = -1; }
static inline int dfsStackIsEmpty(const dfs_stack_t* s) { return s->top == -1; }
static inline void dfsStackPush(dfs_stack_t* s, int val) {
    if (s->top < ROWS * COLS - 1) {
        s->data[++s->top] = val;
    }
}
static inline int dfsStackPop(dfs_stack_t* s, int* val) {
    if (s->top < 0) return -1;
    *val = s->data[s->top--];
    return 0;
}

/* ==================== FASE 1: TAD FILA CIRCULAR ==================== */

/*
 * Inicializa a fila circular com front = 0 e rear = 0.
 * Caso de borda: ignore se q == NULL.
 */
void queueInit(queue_t* q) {
    // TODO
    (void)q;
}

/*
 * Retorna 1 se a fila estiver vazia (front == rear) ou q == NULL; 0 caso contrario.
 */
int queueIsEmpty(const queue_t* q) {
    // TODO
    (void)q;
    return 0;
}

/*
 * Retorna 1 se a fila estiver cheia ((rear + 1) % QUEUE_MAX == front) ou q == NULL.
 * Lembre-se: a capacidade util de uma fila circular com sentinela e QUEUE_MAX - 1.
 */
int queueIsFull(const queue_t* q) {
    // TODO
    (void)q;
    return 0;
}

/*
 * Retorna a quantidade atual de elementos na fila usando aritmetica modular:
 * (rear - front + QUEUE_MAX) % QUEUE_MAX. Retorna 0 se q == NULL.
 */
int queueLength(const queue_t* q) {
    // TODO
    (void)q;
    return 0;
}

/*
 * Imprime os elementos da fila de front ate rear (respeitando o wrap-around circular).
 */
void queuePrint(const queue_t* q) {
    // TODO
    (void)q;
}

/*
 * Enfileira 'val' no fim (rear) da fila circular.
 * Retorno:
 * - ERR_QUEUE_OVERFLOW se queueIsFull(q) ou q == NULL.
 * - ERR_QUEUE_OK em caso de sucesso.
 */
queue_status_t queueEnqueue(queue_t* q, int val) {
    // TODO
    (void)q;
    (void)val;
    return ERR_QUEUE_OVERFLOW;
}

/*
 * Desenfileira o elemento da frente (front) de 'q' e salva em *val (se val != NULL).
 * Retorno:
 * - ERR_QUEUE_UNDERFLOW se queueIsEmpty(q) ou q == NULL.
 * - ERR_QUEUE_OK em caso de sucesso.
 */
queue_status_t queueDequeue(queue_t* q, int* val) {
    // TODO
    (void)q;
    (void)val;
    return ERR_QUEUE_UNDERFLOW;
}

/*
 * Move o elemento da frente de 'src' para o fim de 'dst'.
 * Restricoes:
 * - Se src estiver vazia, retorne ERR_QUEUE_UNDERFLOW.
 * - Se dst estiver cheia, retorne ERR_QUEUE_OVERFLOW SEM remover de src.
 * - Em caso de sucesso, retorne ERR_QUEUE_OK.
 */
queue_status_t queueMove(queue_t* src, queue_t* dst) {
    // TODO
    (void)src;
    (void)dst;
    return ERR_QUEUE_UNDERFLOW;
}

/* ==================== FASE 2: LABIRINTO (BFS / DFS) ==================== */

/*
 * Imprime o labirinto 10x10 linearizado (ROWS x COLS).
 * Sugestao: imprima '#' para parede (-1), '.' para corredor livre (0) e o numero da distancia (> 0).
 */
void dungeonPrint(const int* dungeon) {
    // TODO
    (void)dungeon;
}

/*
 * Resolve o labirinto 'dungeon' (tamanho ROWS * COLS) de IN ate OUT usando BFS iterativo
 * com queue_t.
 * Regras e convencao:
 * - 0 = corredor livre, -1 = parede.
 * - Marque dungeon[IN] = 1 no inicio e enfileire IN.
 * - Para cada celula 'curr' desenfileirada, verifique os 4 vizinhos (N, S, L, O).
 * - Se o vizinho 'next' estiver livre (dungeon[next] == 0), marque dungeon[next] = dungeon[curr] + 1
 *   NO MOMENTO DE ENFILEIRAR (para evitar visitas duplicadas na fila!).
 * - Ao terminar (ou atingir OUT), dungeon[OUT] tera 1 + distancia_minima (0 se inalcancavel).
 */
void dungeonSolveBFS(int* dungeon) {
    // TODO
    (void)dungeon;
}

/*
 * Resolve o labirinto 'dungeon' de IN ate OUT usando DFS iterativo com dfs_stack_t
 * (sem recursao!).
 * Regras:
 * - Marque dungeon[IN] = 1 e empilhe IN.
 * - Ao empilhar (ou visitar) um vizinho livre (dungeon[next] == 0), registre dungeon[next] = dungeon[curr] + 1.
 * - Pare quando alcancar OUT ou a pilha esvaziar.
 */
void dungeonSolveDFS(int* dungeon) {
    // TODO
    (void)dungeon;
}

/* ============================ BATERIA DE TESTES ============================ */

static void test_fase1_fila_circular(void) {
    queue_t q, d;
    int val = -1;

    queueInit(&q);
    queueInit(&d);

    assert(queueIsEmpty(&q) == 1);
    assert(queueIsFull(&q) == 0);
    assert(queueLength(&q) == 0);
    assert(queueDequeue(&q, &val) == ERR_QUEUE_UNDERFLOW);

    /* Capacidade util de fila circular com sentinela e QUEUE_MAX - 1 */
    for (int i = 0; i < QUEUE_MAX - 1; i++) {
        assert(queueEnqueue(&q, i) == ERR_QUEUE_OK);
        assert(queueLength(&q) == i + 1);
    }
    assert(queueIsFull(&q) == 1);
    assert(queueEnqueue(&q, 999) == ERR_QUEUE_OVERFLOW);

    /* queueMove com src vazia / dst cheia */
    assert(queueMove(&d, &q) == ERR_QUEUE_UNDERFLOW);
    for (int i = 0; i < QUEUE_MAX - 1; i++) {
        assert(queueEnqueue(&d, i) == ERR_QUEUE_OK);
    }
    assert(queueMove(&q, &d) == ERR_QUEUE_OVERFLOW);
    assert(queueLength(&q) == QUEUE_MAX - 1);

    /* Esvazia q e d */
    for (int i = 0; i < QUEUE_MAX - 1; i++) {
        assert(queueDequeue(&q, &val) == ERR_QUEUE_OK);
        assert(val == i);
    }
    assert(queueIsEmpty(&q) == 1);

    /* Teste de wrap-around: mais de 2 * QUEUE_MAX operacoes mantendo 5 elementos ativos */
    for (int i = 0; i < 5; i++) {
        assert(queueEnqueue(&q, i) == ERR_QUEUE_OK);
    }
    for (int step = 5; step < 3 * QUEUE_MAX; step++) {
        assert(queueDequeue(&q, &val) == ERR_QUEUE_OK);
        assert(val == step - 5);
        assert(queueEnqueue(&q, step) == ERR_QUEUE_OK);
        assert(queueLength(&q) == 5);
    }

    printf("[OK] Fase 1: Fila Circular (capacidade QUEUE_MAX-1 / wrap-around / queueMove)\n");
}

static void test_fase2_labirinto(void) {
    /*
     * Labirinto 10x10 com dois caminhos entre IN=(1,1) e OUT=(8,8):
     * - Caminho curto (topo/direita): (1,1)->(1,8)->(8,8) = 14 passos -> dungeon[OUT] == 15
     * - Caminho alternativo mais longo por baixo/centro
     */
    const int base[ROWS * COLS] = {
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1,  0,  0,  0,  0,  0,  0,  0,  0, -1,
        -1,  0, -1, -1, -1, -1, -1, -1,  0, -1,
        -1,  0, -1,  0,  0,  0,  0, -1,  0, -1,
        -1,  0, -1,  0, -1, -1,  0, -1,  0, -1,
        -1,  0,  0,  0, -1, -1,  0, -1,  0, -1,
        -1, -1, -1, -1, -1, -1,  0, -1,  0, -1,
        -1,  0,  0,  0,  0,  0,  0, -1,  0, -1,
        -1,  0, -1, -1, -1, -1,  0,  0,  0, -1,
        -1, -1, -1, -1, -1, -1, -1, -1, -1, -1
    };

    int map_bfs[ROWS * COLS];
    int map_dfs[ROWS * COLS];
    memcpy(map_bfs, base, sizeof(base));
    memcpy(map_dfs, base, sizeof(base));

    dungeonSolveBFS(map_bfs);
    dungeonSolveDFS(map_dfs);

    assert(map_bfs[IN] == 1);
    assert(map_bfs[OUT] == 15); /* 1 + 14 passos (caminho minimo garantido) */
    assert(map_dfs[IN] == 1);
    assert(map_dfs[OUT] > 0);   /* DFS deve encontrar algum caminho ate OUT */
    assert(map_bfs[OUT] <= map_dfs[OUT]);

    printf("[OK] Fase 2: Labirinto (BFS=%d, DFS=%d)\n", map_bfs[OUT], map_dfs[OUT]);
}

int main(void) {
    test_fase1_fila_circular();
    test_fase2_labirinto();

    printf("Todos os testes do Modulo 4 passaram!\n");
    return 0;
}
