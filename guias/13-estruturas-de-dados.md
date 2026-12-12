---
layout: default
title: 13. Estruturas de Dados Básicas
---

[🏠 Início](../README.md) | [⬅️ Anterior: Modularização](12-modularizacao.md) | [Próximo ➡️](14-manipulacao-bit-a-bit.md)

---

# 13. Estruturas de Dados Básicas

## O que você precisa saber

Estruturas de dados combinam organização de memória com regras bem definidas de acesso. Em C, listas encadeadas ligam nós individuais na `Heap` por ponteiros (inserção/remoção flexível), pilhas impõem disciplina **LIFO** (*Last In, First Out*) e filas circulares impõem disciplina **FIFO** (*First In, First Out*) em tempo $O(1)$.

## Conceitos principais

- **TAD (Tipo Abstrato de Dados)**: separa a interface pública (`.h`) da implementação interna (`.c`), podendo ocultar a `struct` com um ponteiro opaco (`typedef struct pilha Pilha;`).
- **Lista encadeada**: nós `struct no { int dado; struct no *prox; }` na `Heap` terminados em `NULL`; alterar a cabeça exige `No **cabeca`.
- **Pilha (LIFO)**: `push` e `pop` ocorrem sempre no `topo` ($O(1)$); requer tratamento de *overflow* e *underflow*.
- **Fila circular (FIFO)**: `enqueue` no `fim` e `dequeue` no `inicio` usando `% MAX`; com sentinela, vazia é `inicio == fim`, cheia é `(fim + 1) % MAX == inicio` e tamanho é `(fim - inicio + MAX) % MAX`.
- **Big-O básico**: $O(1)$ (tempo constante, ex.: acesso em vetor, `push`/`pop`/`enqueue`) vs. $O(n)$ (tempo linear, ex.: busca ou percurso em lista).

## Sintaxe essencial

```c
typedef struct no {
    int dado;
    struct no *prox;
} No;

void inserir_inicio(No **cabeca, int valor) {
    No *novo = malloc(sizeof(No));
    if (novo == NULL) return;
    novo->dado = valor;
    novo->prox = *cabeca;
    *cabeca = novo;
}

void liberar_lista(No **cabeca) {
    No *atual = *cabeca;
    while (atual != NULL) {
        No *prox = atual->prox; // salva antes do free!
        free(atual);
        atual = prox;
    }
    *cabeca = NULL;
}
```

## Na prática

```bash
gcc estruturas.c -Wall -Wextra -o estruturas
./estruturas
```

Para validar o *wrap-around* de uma fila circular, teste enfileirar até quase encher, remover alguns elementos e enfileirar novamente mais vezes do que o tamanho do vetor, conferindo `fila_tamanho(&f)` a cada passo.

## Erros comuns

* Chamar `free(atual)` antes de salvar `atual->prox` (*use-after-free*).
* Passar `No *cabeca` em vez de `No **cabeca` ao tentar modificar o primeiro nó da lista.
* Esquecer de inicializar `novo->prox = NULL` ao criar um nó.
* Calcular tamanho na fila circular como `(fim - inicio) % MAX` sem somar `+ MAX` (em C, módulo negativo retorna negativo).

## Exercícios

1. Implemente `inserir_fim`, busca e `liberar_lista` em uma lista encadeada simples sem vazamentos de memória.
2. Use uma pilha de `char` para verificar se os delimitadores `()`, `[]` e `{}` de uma string estão balanceados.
3. Implemente uma fila circular com `FILA_MAX = 5` e teste o *wrap-around* dos índices.
4. Implemente `void inverter_lista(No **cabeca)` invertendo uma lista encadeada *in-place* com três ponteiros (`ant`, `atual`, `prox`).

## Para aprofundar

Se a apostila em LaTeX estiver disponível, consulte o capítulo **Estruturas de Dados Básicas** (Capítulo 13), que traz diagramas de memória de listas e filas circulares, tabela de complexidade Big-O e TAD opaco completo.
