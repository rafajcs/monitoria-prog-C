---
layout: default
title: 15. Recursão
---

[🏠 Início](../README.md) | [⬅️ Anterior: Manipulação Bit a Bit](14-manipulacao-bit-a-bit.md) | [Próximo ➡️](16-depuracao.md)

---

# 15. Recursão

## O que você precisa saber

Uma função recursiva resolve um problema chamando **a si mesma** sobre uma instância estritamente menor do mesmo problema até atingir um **caso base** que responde diretamente. Cada chamada cria um quadro próprio na `Stack`, o que torna soluções em árvores e divisão e conquista muito claras, mas exige atenção à profundidade máxima.

## Conceitos principais

- **Caso base**: condição de parada sem chamada recursiva (impede loop infinito).
- **Caso recursivo**: reduz o problema em direção ao caso base e combina o retorno.
- **Pilha de chamadas (`Stack`)**: cada nível da recursão ocupa um novo *stack frame*; profundidade excessiva causa *stack overflow*.
- **Ida vs. volta**: instruções antes da chamada executam na descida; instruções depois executam no retorno da pilha.
- **Recursão vs. Iteração**: laços usam $O(1)$ de memória e evitam sobrecarga; recursão brilha em busca binária, ordenação ($O(n\log n)$) e estruturas hierárquicas.

## Sintaxe essencial

```c
int fatorial(int n) {
    if (n <= 1) return 1;            // caso base
    return n * fatorial(n - 1);      // caso recursivo
}

int busca_binaria(const int v[], int ini, int fim, int alvo) {
    if (ini > fim) return -1;        // nao encontrado
    int meio = ini + (fim - ini) / 2;
    if (v[meio] == alvo) return meio;
    if (alvo < v[meio]) return busca_binaria(v, ini, meio - 1, alvo);
    return busca_binaria(v, meio + 1, fim, alvo);
}
```

## Na prática

```bash
gcc recursao.c -Wall -Wextra -o recursao
./recursao
```

Trace no papel as fases de ida e volta de `fatorial(4)` ou imprima o valor de `n` antes e depois da chamada recursiva para observar o empilhamento e o desempilhamento dos quadros.

## Erros comuns

* Esquecer o caso base ou chamar a função sem diminuir a entrada (*stack overflow*).
* Esquecer o `return` antes da chamada recursiva (`fatorial(n - 1);`).
* Usar recursão ingênua com múltiplas ramificações repetidas (ex.: `fib(n - 1) + fib(n - 2)` cresce em $O(2^n)$).

## Exercícios

1. Implemente `long potencia(int base, int exp)` recursivamente.
2. Implemente `int soma_digitos(int n)` usando `n % 10` e `n / 10`.
3. Verifique recursivamente se um vetor é palíndromo (`eh_palindromo(v, 0, n - 1)`).
4. Imprima um número em binário recursivamente aproveitando o retorno após `imprimir_binario_rec(n / 2)`.

## Para aprofundar

Se a apostila em LaTeX estiver disponível, consulte o capítulo **Recursão** (Capítulo 15), com rastreamento completo em tabela na `Stack`, comparação com iteração e Torres de Hanói.
