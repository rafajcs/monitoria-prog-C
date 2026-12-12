---
layout: default
title: 11. Structs e Enums
---

[🏠 Início](../README.md) | [⬅️ Anterior: Alocação Dinâmica](10-alocacao-dinamica.md) | [Próximo ➡️](12-modularizacao.md)

---

# 11. Structs e Enums

## O que você precisa saber

Uma `struct` agrupa variáveis de tipos diferentes sob um único tipo composto na memória, permitindo modelar entidades completas (como `Aluno`, `Ponto` ou `Produto`). Já um `enum` cria nomes legíveis para um conjunto fixo de constantes inteiras, substituindo números mágicos em estados e menus.

## Conceitos principais

- **`struct`**: armazena campos heterogêneos em um bloco contíguo de memória; precisa de `;` após a chave de fechamento `}`.
- **`.` vs. `->`**: use `.` quando tiver a própria `struct` (`a.media`), e `->` quando tiver um **ponteiro** para ela (`p->media`, equivalente a `(*p).media`).
- **Passagem para funções**: prefira `const Tipo *` (leitura eficiente sem cópia) ou `Tipo *` (modificação do original).
- **`typedef`**: cria um apelido limpo para o tipo (`typedef struct { ... } Aluno;`); em structs autorreferenciadas (listas/árvores), mantenha uma *tag* (`typedef struct no { struct no *prox; } No;`).
- **`enum`**: define constantes inteiras sequenciais a partir de `0` (ou com valores explícitos), ideal para `switch`.
- **Alinhamento (*padding*)**: o compilador pode inserir bytes vazios entre campos para alinhar dados na memória — use sempre `sizeof(Tipo)`.

## Sintaxe essencial

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum { PENDENTE, CONCLUIDO } Status;

typedef struct {
    int id;
    char nome[40];
    Status status;
} Tarefa;

void concluir(Tarefa *t) {
    t->status = CONCLUIDO; // modifica atraves do ponteiro
}

int main(void) {
    Tarefa *t = malloc(sizeof(Tarefa));
    if (t == NULL) return 1;

    t->id = 1;
    strcpy(t->nome, "Estudar structs");
    t->status = PENDENTE;
    concluir(t);

    free(t);
    return 0;
}
```

## Na prática

```bash
gcc structs.c -Wall -Wextra -o structs
./structs
```

Teste declarar duas structs com os mesmos campos em ordens diferentes (`char`, `double`, `char`, `int` vs. `double`, `int`, `char`, `char`) e imprima `sizeof` com `%zu` para observar o impacto do alinhamento na memória.

## Erros comuns

* Esquecer o `;` após o fechamento `}` da definição da `struct`.
* Usar `=` em um campo de string (`t.nome = "Oi";`) em vez de `strcpy(t.nome, "Oi");`.
* Escrever `*p.campo` sem parênteses (o compilador lê `*(p.campo)`): use `p->campo`.
* Tentar comparar duas structs diretamente com `a == b` (é preciso comparar campo a campo).
* Supor que `sizeof(struct)` é sempre a soma exata dos tamanhos dos campos, ignorando o *padding*.

## Exercícios

1. Crie uma `struct Ponto { double x; double y; };` e implemente `double distancia(const Ponto *a, const Ponto *b)`.
2. Crie um `Produto` (código, nome, preço) com funções para aplicar desconto via ponteiro e exibir via `const Produto *`.
3. Aloque um vetor dinâmico de `n` alunos na `Heap` com `calloc`, leia os dados e devolva um ponteiro para o aluno de maior média.
4. Implemente um menu com `typedef enum` e `switch` dentro de um `do-while`.

## Para aprofundar

Se a apostila em LaTeX estiver disponível, consulte o capítulo **Structs e Enums** (Capítulo 11), que detalha inicialização designada, structs autorreferenciadas com `typedef` e diagramas de *padding* em memória.
