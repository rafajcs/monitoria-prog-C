---
layout: default
title: 17. Algoritmos de Ordenação
---

[🏠 Início](../README.md) | [⬅️ Anterior: Depuração](16-depuracao.md)

---

# 17. Algoritmos de Ordenação

## O que você precisa saber

Ordenar dados viabiliza a busca binária ($O(\log n)$) e simplifica relatórios e agrupamentos. Algoritmos simples ($O(n^2)$) são fáceis de escrever e ótimos para vetores pequenos ou quase ordenados, enquanto algoritmos de divisão e conquista ($O(n \log n)$) escalam para centenas de milhares de elementos.

## Conceitos principais

- **In-place**: ordena no próprio vetor usando apenas memória extra constante $O(1)$ (ou pilha $O(\log n)$ no Quick Sort).
- **Estabilidade**: preserva a ordem relativa original entre elementos com chaves iguais.
- **Quadráticos ($O(n^2)$)**:
  - **Bubble Sort**: flutua o maior elemento a cada passada (com flag `trocou`, melhor caso $O(n)$).
  - **Selection Sort**: seleciona o menor e faz no máximo $n - 1$ trocas, mas sempre compara $O(n^2)$ e não é estável.
  - **Insertion Sort**: insere cada item na parte já ordenada; excelente em vetores pequenos ou quase ordenados ($O(n)$ no melhor caso).
- **Log-lineares ($O(n \log n)$)**:
  - **Merge Sort**: divide ao meio e intercala usando buffer auxiliar $O(n)$; estável e sempre $O(n \log n)$.
  - **Quick Sort**: particiona em torno de um pivô; muito rápido na prática, mas cai para $O(n^2)$ se o pivô for mal escolhido em vetor já ordenado.

## Sintaxe essencial

```c
void insertion_sort(int v[], int n) {
    for (int i = 1; i < n; i++) {
        int chave = v[i], j = i - 1;
        while (j >= 0 && v[j] > chave) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

/* Padrao de assinatura publica chamando auxiliar recursiva */
void quick_sort(int v[], int n) {
    if (v == NULL || n <= 1) return;
    quick_sort_rec(v, 0, n - 1);
}
```

## Na prática

```bash
gcc ordenacao.c -Wall -Wextra -o ordenacao
./ordenacao
```

Teste comparar a saída de `merge_sort` e `quick_sort` nos mesmos casos de borda: vetor vazio (`n = 0`), unitário (`n = 1`), já ordenado, ordem inversa e com elementos repetidos.

## Erros comuns

* Esquecer de liberar o vetor auxiliar (`free(aux)`) na intercalação do Merge Sort.
* Usar `v[i] < v[j]` em vez de `<=` no Merge Sort (quebrando a estabilidade).
* Escolher sempre `v[fim]` como pivô no Quick Sort para entradas já ordenadas (pior caso $O(n^2)$).
* Misturar a assinatura pública `(int v[], int n)` com a recursiva `(int v[], int ini, int fim)`.

## Exercícios

1. Rastreie manualmente o vetor `[7, 2, 5, 1, 4]` com Insertion Sort e Selection Sort.
2. Conte comparações e trocas dos algoritmos $O(n^2)$ em vetores ordenados, reversos e aleatórios.
3. Implemente Merge Sort e valide com `-fsanitize=address` ou Valgrind que não há vazamentos.
4. Use `qsort` de `<stdlib.h>` para ordenar um vetor de `struct Produto` por preço.

## Para aprofundar

Se a apostila em LaTeX estiver disponível, consulte o capítulo **Algoritmos de Ordenação** (Capítulo 17), que traz implementações completas, tabela comparativa e critérios práticos de escolha.
