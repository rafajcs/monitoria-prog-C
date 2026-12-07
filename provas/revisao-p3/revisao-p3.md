---
layout: default
title: Revisão Prova 3
---

[🏠 Início](../../README.md)

# Revisão Prova 3 — Programação C

## Visão Geral dos Módulos

| Módulo | Arquivo | Estrutura na Memória | Conceito / Fórmula-chave |
|---|---|---|---|
| **M1** | [01_ponteiros_arquivos.c](01_ponteiros_arquivos.c) | `int**` $\rightarrow$ bloco na *Heap* + `FILE*` | Alocação por referência `(*arr)[i]` e E/S com verificação de `NULL` |
| **M2** | [02_ordenacao.c](02_ordenacao.c) | Vetor contíguo `int*` | $O(n^2)$ (Bubble/Sel/Ins) vs. $O(n\log n)$ (Merge/Quick/Heap) |
| **M3** | [03_pilha_hanoi.c](03_pilha_hanoi.c) | `stack_t` estática (`top` em `[-1..MAX-1]`) | LIFO, *overflow*/*underflow* e recursão em Hanói |
| **M4** | [04_fila_labirinto.c](04_fila_labirinto.c) | `queue_t` circular + matriz `ROWS * COLS` | Capacidade útil `MAX - 1`, BFS (fila) vs. DFS iterativo (pilha) |
| **M5** | [05a_lista_simples.c](05a_lista_simples.c) / [05b_lista_dupla.c](05b_lista_dupla.c) | Nós na *Heap* (`next` / `prev`) | `node_t** head`, salvar `curr->next` antes de `free(curr)` |
| **M6** | [06_grafos_sgb.c](06_grafos_sgb.c) | `Graph` $\rightarrow$ `Vertex[]` $\rightarrow$ `Arc*` | Lista de adjacência SGB, `a->tip - g->vertices`, `(i - 1 + n) % n` |

## Mini-Diagramas de Memória

```text
M1 (int**):    &v (Stack) ──▶ arr (int**) ──▶ *arr (Heap) ──▶ [ a0 | a1 | a2 ]

M4 (Circular): [  | F | x | y | R |  ]   (R+1) % MAX == F -> cheia | F == R -> vazia

M6 (SGB):      Graph.vertices ──▶ [ V0 | V1 | ... ]
                                    │
                                    ▼ .arcs
                                   Arc(tip=&V1) ──▶ Arc(tip=&V4) ──▶ NULL
```

## Snippets de Referência Rápida

### Ponteiro duplo (`int**` e `node_t**`)
```c
*arr = malloc((size_t)size * sizeof(int));
(*arr)[i] = valor;          // parênteses obrigatórios!
(*head) = novo_no;          // altera o ponteiro head fora da função
node_t* prox = (*head)->next;
```

### Fila circular (`QUEUE_MAX` com 1 posição sentinela)
```c
int queueIsEmpty(const queue_t* q) { return q->front == q->rear; }
int queueIsFull(const queue_t* q)  { return (q->rear + 1) % QUEUE_MAX == q->front; }
int queueLength(const queue_t* q)  { return (q->rear - q->front + QUEUE_MAX) % QUEUE_MAX; }
// Avanço modular em enqueue/dequeue:
q->rear  = (q->rear + 1) % QUEUE_MAX;
q->front = (q->front + 1) % QUEUE_MAX;
```

### Inserção na cabeça e remoção segura sem *use-after-free*
```c
novo->next = *head;         // inserção no início
*head = novo;

while (curr != NULL) {      // liberação completa da lista
    node_t* next = curr->next;
    free(curr);
    curr = next;
}
```

### Adição de arco e cálculo de índice em grafos SGB
```c
Arc* a = malloc(sizeof(Arc));
a->tip = &g->vertices[v];
a->len = len;
a->next = g->vertices[u].arcs;
g->vertices[u].arcs = a;
// Índice do destino a partir do ponteiro tip:
long idx = a->tip - g->vertices;
```

## Cascas de Banana da Prova 3

- **Módulo negativo em C:** `(-1) % n == -1` (não `n - 1`). Em polígono/fila, use sempre `(i - 1 + n) % n`.
- **Precedência de operadores:** `*arr[i]` indexa `arr` e desreferencia (`*(arr[i])`); use sempre `(*arr)[i]` e `(*head)->next`.
- **`srand(time(NULL))`:** chame **uma única vez** no `main()`, nunca dentro de `Rand()`, ou todas as chamadas no mesmo segundo repetirão valores.
- **BFS no labirinto:** marque como visitado (`dungeon[v] = dist + 1`) ao **enfileirar** (não ao desenfileirar) para evitar nós duplicados na fila; garanta `QUEUE_MAX >= ROWS * COLS + 1`.
- **Nós em listas:** inicialize `next = NULL` e `prev = NULL` em `nodeCreate`; na lista dupla, declare `struct node_t* prev;` (ponteiro, nunca por valor).
- **Ordem do `free`:** sempre salve `curr->next` antes de chamar `free(curr)` e reatribua `*head = NULL` ao esvaziar.
- **`arrQuickSort` vs. auxiliar recursiva:** mantenha a assinatura pública `void arrQuickSort(int* arr, int size)` chamando `quickSortRec(arr, 0, size - 1)`.

## Checklist de 5 Minutos Antes da Entrega

1. Compilar com `gcc -std=c11 -Wall -Wextra -Werror arquivo.c -o prog` (zero *warnings*).
2. No Linux/WSL, rodar com `-fsanitize=address,undefined` (ou `valgrind --leak-check=full`) para zerar *leaks* e acessos inválidos.
3. Conferir retorno de `malloc`, `calloc`, `realloc` e `fopen` contra `NULL`.
4. Garantir casos de borda: `size = 0`, `size = 1`, lista vazia, remoção da cabeça/cauda e chave inexistente.
5. Conferir se todo bloco alocado na *Heap* tem `free` correspondente (em grafos: cada `Arc`, depois `vertices`, depois `Graph`).
