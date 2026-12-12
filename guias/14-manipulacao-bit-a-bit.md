---
layout: default
title: 14. Manipulação Bit a Bit
---

[🏠 Início](../README.md) | [⬅️ Anterior: Estruturas de Dados Básicas](13-estruturas-de-dados.md) | [Próximo ➡️](15-recursao.md)

---

# 14. Manipulação Bit a Bit

## O que você precisa saber

Operadores *bitwise* manipulam os bits individuais de um inteiro diretamente. Eles são essenciais para controlar registradores de hardware, empacotar várias opções booleanas (*flags*) em um único inteiro e extrair campos compactos (como bytes de uma cor RGB). Prefira sempre tipos **sem sinal** (`unsigned int`, `uint8_t`, `uint32_t`).

## Conceitos principais

- **AND (`&`)**: resulta `1` só se ambos forem `1` — usado para **testar** ou **zerar** bits.
- **OR (`|`)**: resulta `1` se ao menos um for `1` — usado para **ligar** bits.
- **XOR (`^`)**: resulta `1` se os bits forem diferentes — usado para **alternar** (*toggle*) bits.
- **NOT (`~`)**: inverte todos os bits (`0` $\leftrightarrow$ `1`).
- **Deslocamentos (`<<` e `>>`)**: movem bits à esquerda ($\times 2^k$) ou à direita ($\div 2^k$ em `unsigned`).
- **Máscara `(1u << k)`**: isola exatamente o bit da posição `k` (contada a partir de `0`, da direita para a esquerda).

## Sintaxe essencial

```c
#include <stdint.h>

unsigned int reg = 0u;
unsigned int mask = (1u << 3); // isola o bit 3

reg |= mask;                   // ligar bit 3
reg &= ~mask;                  // desligar bit 3
reg ^= mask;                   // alternar bit 3

if ((reg & mask) != 0u) {      // testar bit 3 (parenteses obrigatorios!)
    // bit 3 ativo
}

uint32_t cor = 0x3A8F2Cu;
uint8_t r = (cor >> 16) & 0xFFu;
```

## Na prática

```bash
gcc bits.c -Wall -Wextra -o bits
./bits
```

Implemente um pequeno sistema de permissões com `enum` (`1u << 0`, `1u << 1`, `1u << 2`) combinando flags com `|` e removendo com `&= ~flag`.

## Erros comuns

* Confundir operadores bit a bit (`&`, `|`) com lógicos (`&&`, `||`).
* Esquecer parênteses em `(x & mask) != 0`: em C, `==` e `!=` têm precedência maior que `&`.
* Usar tipos com sinal (`int`) ao deslocar o bit de sinal (`1 << 31`) ou deslocar mais bits do que o tamanho do tipo.

## Exercícios

1. Escreva `void imprimir_binario(uint8_t n)` imprimindo os 8 bits de `n` com `>>` e `&`.
2. Crie funções `ligar_bit`, `desligar_bit`, `alternar_bit` e `ler_bit` sobre `unsigned int *reg`.
3. Conte quantos bits `1` existem em um `unsigned int` usando `n &= (n - 1)`.
4. Escreva `criar_rgb(r, g, b)` e `extrair_rgb(cor, &r, &g, &b)` usando `uint32_t` e `uint8_t`.

## Para aprofundar

Se a apostila em LaTeX estiver disponível, consulte o capítulo **Manipulação Bit a Bit** (Capítulo 14), que explica LSB/MSB, complemento de dois, sistema de *flags* e operações com registradores.
