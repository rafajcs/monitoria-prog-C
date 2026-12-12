---
layout: default
title: 16. Depuração
---

[🏠 Início](../README.md) | [⬅️ Anterior: Recursão](15-recursao.md) | [Próximo ➡️](17-algoritmos-de-ordenacao.md)

---

# 16. Depuração

## O que você precisa saber

Depurar é investigar bugs de forma metódica em vez de alterar o código no chute. Em C, combinar os avisos do compilador (`-Wall -Wextra`), a execução controlada linha a linha com **GDB** (`-g`) e detectores automáticos de memória (`-fsanitize=address,undefined` ou **Valgrind**) localiza em segundos falhas como *Segmentation Fault*, ponteiros nulos e vazamentos.

## Conceitos principais

- **Avisos do compilador**: `-Wall -Wextra` denuncia retorno ausente, `if (x = 0)` e formatos errados de `printf` antes mesmo de executar.
- **Símbolos de depuração (`-g`)**: inclui nomes de variáveis e linhas do código no executável para o GDB ler.
- **GDB essencial**: `break` (pausar), `run` (rodar), `next` (próxima linha sem entrar em funções), `step` (entra na função), `print` (inspecionar) e `backtrace` / `bt` (ver pilha de chamadas).
- **Sanitizers (`-fsanitize=address,undefined`) e Valgrind**: detectam automaticamente acesso fora do vetor, *use-after-free*, *double-free* e *memory leaks*.

## Sintaxe essencial

```bash
# 1. Compilar com avisos e simbolos para o GDB
gcc -std=c11 -Wall -Wextra -g programa.c -o programa
gdb ./programa
# Dentro do GDB:
#   (gdb) break main
#   (gdb) run
#   (gdb) next          # ou 'step' para entrar na funcao
#   (gdb) print *v@5    # exibe 5 posicoes de um vetor na Heap
#   (gdb) backtrace     # mostra quem chamou quem em caso de crash

# 2. Compilar e rodar com AddressSanitizer + UBSan (Linux/macOS/WSL)
gcc -std=c11 -Wall -Wextra -g -fsanitize=address,undefined programa.c -o programa
./programa

# 3. Verificar vazamentos com Valgrind (Linux)
valgrind --leak-check=full --track-origins=yes ./programa
```

## Na prática

Sempre que um programa com ponteiros ou listas travar com `Segmentation fault`, não tente adivinhar a linha: compile com `-g`, rode dentro do `gdb`, digite `run` e, assim que travar, digite `bt` (*backtrace*) para ver exatamente a função, a linha e os parâmetros recebidos.

## Erros comuns

* Compilar sem `-g` e tentar depurar no GDB (o depurador não mostra linhas nem variáveis).
* Ignorar *warnings* do compilador até eles virarem falhas silenciosas em tempo de execução.
* Usar `step` em chamadas de `printf`/`scanf` (use `next` para não entrar na biblioteca padrão).
* Entregar código com `malloc`/`free` sem checar vazamentos com Valgrind ou `-fsanitize=address`.

## Exercícios

1. Compile um programa com `if (x = 5)` e retorno faltando com e sem `-Wall -Wextra`, comparando as mensagens.
2. Crie um programa com acesso fora dos limites `i <= 5` em um vetor e inspecione o laço no GDB com `break` e `display i`.
3. Provoque um *Segmentation Fault* passando `NULL` através de duas funções e localize a origem com `backtrace` e `frame 1`.
4. Remova o `free` de uma lista encadeada e leia o relatório de vazamento com Valgrind ou `-fsanitize=address`.

## Para aprofundar

Se a apostila em LaTeX estiver disponível, consulte o capítulo **Depuração** (Capítulo 16), que traz o fluxo completo do método de depuração, tabela de comandos do GDB e interpretação de relatórios do Valgrind/ASan.
