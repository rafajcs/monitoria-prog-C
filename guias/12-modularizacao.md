---
layout: default
title: 12. Modularização
---

[🏠 Início](../README.md) | [⬅️ Anterior: Structs e Enums](11-structs-e-enums.md) | [Próximo ➡️](13-estruturas-de-dados.md)

---

# 12. Modularização

## O que você precisa saber

Modularizar um programa em C é dividir o código em unidades independentes separando **interface** (arquivos `.h`, com tipos, constantes e protótipos) de **implementação** (arquivos `.c`, com o corpo das funções). Isso facilita a leitura, permite compilar apenas o que mudou (`gcc -c`) e evita conflitos de nomes.

## Conceitos principais

- **Arquivo `.h` (Cabeçalho)**: contém apenas declarações públicas (`#define`, `typedef`, `struct`, `enum`, protótipos e eventuais `extern`) — **nunca** corpos de funções comuns ou definições de variáveis globais.
- **Arquivo `.c` (Implementação)**: inclui seu próprio `.h` na primeira linha para o compilador validar as assinaturas e implementa as funções.
- **Include Guards**: bloco `#ifndef NOME_H` / `#define NOME_H` / `#endif` que impede um `.h` de ser processado duas vezes na mesma unidade de tradução.
- **`static` em nível de arquivo**: oculta funções auxiliares e variáveis globais internas dentro do próprio `.c` (*internal linkage*).
- **Compilação separada e Linkagem**: cada `.c` gera um arquivo objeto `.o` (`gcc -c`), e o *linker* une todos os `.o` e bibliotecas (como `-lm`) no executável final.

## Sintaxe essencial

```c
/* ponto.h */
#ifndef PONTO_H
#define PONTO_H

typedef struct { double x; double y; } Ponto;
double distancia(const Ponto *a, const Ponto *b);

#endif /* PONTO_H */
```

```c
/* ponto.c */
#include "ponto.h"
#include <math.h>

static double quad(double v) { return v * v; } // privada ao modulo

double distancia(const Ponto *a, const Ponto *b) {
    return sqrt(quad(b->x - a->x) + quad(b->y - a->y));
}
```

## Na prática

```bash
# Compilacao direta:
gcc -Wall -Wextra main.c ponto.c -lm -o programa

# Compilacao separada em duas etapas:
gcc -Wall -Wextra -c ponto.c -o ponto.o
gcc -Wall -Wextra -c main.c -o main.o
gcc main.o ponto.o -lm -o programa
./programa
```

## Erros comuns

* Fazer `#include "modulo.c"` em vez de `#include "modulo.h"` (causa `multiple definition` na linkagem).
* Esquecer *include guards* nos `.h`, gerando erro de redefinição de `struct`/`typedef` em inclusões indiretas.
* Definir variáveis globais ou corpos de função dentro de um `.h`.
* Esquecer de passar todos os `.c`/`.o` (ou bibliotecas como `-lm`) ao `gcc`, causando `undefined reference`.

## Exercícios

1. Separe `Produto` (`aplicar_desconto`, `exibir_produto`) em `produto.h`, `produto.c` e `main.c` e compile com `gcc -c`.
2. Crie `autor.h` e `livro.h` (que inclui `autor.h`) e teste o papel dos *include guards* incluindo ambos no `main.c`.
3. Crie um módulo `contador.h`/`contador.c` com uma variável interna `static int valor = 0;` inacessível fora de `contador.c`.
4. Implemente um módulo `vetor_din.h`/`vetor_din.c` para um vetor dinâmico com `realloc` seguro.

## Para aprofundar

Se a apostila em LaTeX estiver disponível, consulte o capítulo **Modularização** (Capítulo 12), que detalha declaração vs. definição (`extern`), etapas da build até a linkagem e diagnóstico de erros do *linker*.
