/*
 * Modulo 5b: Lista Duplamente Ligada (integridade bidirecional next e prev)
 *
 * Compilacao (Windows/MinGW):
 *   gcc -std=c11 -Wall -Wextra 05b_lista_dupla.c -o 05b_lista_dupla
 * Compilacao (Linux/WSL com sanitizers):
 *   gcc -std=c11 -Wall -Wextra -fsanitize=address,undefined 05b_lista_dupla.c -o 05b_lista_dupla
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct node_t {
    int data;
    struct node_t* next;
    struct node_t* prev; /* Atencao: ponteiro (struct node_t*), nunca por valor! */
} node_t;

/*
 * Aloca um novo no na Heap com data = val, next = NULL e prev = NULL.
 */
node_t* nodeCreate(int val) {
    // TODO
    (void)val;
    return NULL;
}

/*
 * Libera um unico no. Ignore se node == NULL.
 */
void nodeFree(node_t* node) {
    // TODO
    (void)node;
}

/*
 * Retorna 1 se a lista dupla estiver vazia (head == NULL); 0 caso contrario.
 */
int dlistIsEmpty(const node_t* head) {
    // TODO
    (void)head;
    return 0;
}

/*
 * Retorna a quantidade de nos na lista dupla.
 */
int dlistLength(const node_t* head) {
    // TODO
    (void)head;
    return 0;
}

/*
 * Imprime os nos da lista dupla do inicio ao fim.
 */
void dlistPrint(const node_t* head) {
    // TODO
    (void)head;
}

/*
 * Insere 'val' no inicio da lista dupla, mantendo prev e next consistentes.
 * Restricoes:
 * - Se *head != NULL, o antigo primeiro no deve ter (*head)->prev = novo.
 * - O novo primeiro no deve ter prev = NULL e next = *head.
 */
void dlistInsertStart(node_t** head, int val) {
    // TODO
    (void)head;
    (void)val;
}

/*
 * Insere 'val' no fim da lista dupla, mantendo prev e next consistentes.
 * Caso de borda: se *head == NULL, o novo no vira *head (com prev = NULL e next = NULL).
 */
void dlistInsertEnd(node_t** head, int val) {
    // TODO
    (void)head;
    (void)val;
}

/*
 * Remove o primeiro no da lista dupla e libera sua memoria.
 * Restricoes:
 * - Se o novo *head != NULL, garanta (*head)->prev = NULL!
 * - Se a lista ficar vazia, *head = NULL.
 */
void dlistDeleteStart(node_t** head) {
    // TODO
    (void)head;
}

/*
 * Remove a primeira ocorrencia de 'val' na lista dupla mantendo a ligacao
 * bidirecional intacta (vizinho anterior aponta para curr->next e vizinho seguinte
 * aponta para curr->prev).
 * Casos de borda: lista vazia, 1 unico no, remocao da cabeca, cauda e chave inexistente.
 */
void dlistDeleteKey(node_t** head, int val) {
    // TODO
    (void)head;
    (void)val;
}

/*
 * Libera todos os nos da lista dupla e define *head = NULL.
 */
void dlistFree(node_t** head) {
    // TODO
    (void)head;
}

/* ============================ BATERIA DE TESTES ============================ */

/* Validador de integridade bidirecional: garante que next e prev espelham um ao outro */
static void assertBidirectionalIntegrity(const node_t* head, int expected_len) {
    if (head == NULL) {
        assert(expected_len == 0);
        return;
    }

    assert(head->prev == NULL);

    int fwd = 0;
    const node_t* curr = head;
    const node_t* tail = NULL;
    while (curr != NULL) {
        if (curr->next != NULL) {
            assert(curr->next->prev == curr);
        }
        tail = curr;
        curr = curr->next;
        fwd++;
    }
    assert(fwd == expected_len);

    int bwd = 0;
    curr = tail;
    while (curr != NULL) {
        if (curr->prev != NULL) {
            assert(curr->prev->next == curr);
        }
        curr = curr->prev;
        bwd++;
    }
    assert(bwd == expected_len);
}

static void test_fase1_bordas_e_integridade(void) {
    node_t* head = NULL;

    assert(dlistIsEmpty(head) == 1);
    assertBidirectionalIntegrity(head, 0);

    dlistDeleteStart(&head);
    dlistDeleteKey(&head, 10);
    assertBidirectionalIntegrity(head, 0);

    /* Lista com 1 unico no */
    dlistInsertStart(&head, 99);
    assertBidirectionalIntegrity(head, 1);
    dlistDeleteKey(&head, 123); /* inexistente */
    assertBidirectionalIntegrity(head, 1);
    dlistDeleteKey(&head, 99);
    assert(head == NULL);
    assertBidirectionalIntegrity(head, 0);

    /* Varios nos: inicio, meio, fim */
    dlistInsertEnd(&head, 10);
    dlistInsertEnd(&head, 20);
    dlistInsertEnd(&head, 30);
    dlistInsertStart(&head, 5);
    assertBidirectionalIntegrity(head, 4);

    dlistDeleteKey(&head, 20); /* meio */
    assertBidirectionalIntegrity(head, 3);
    dlistDeleteKey(&head, 30); /* cauda */
    assertBidirectionalIntegrity(head, 2);
    dlistDeleteStart(&head);   /* cabeca */
    assertBidirectionalIntegrity(head, 1);
    assert(head->data == 10);

    dlistFree(&head);
    assert(head == NULL);
    assertBidirectionalIntegrity(head, 0);

    printf("[OK] Fase 1: integridade bidirecional (cabeca / meio / cauda / bordas)\n");
}

static void test_fase2_estresse(void) {
    node_t* head = NULL;

    for (int i = 0; i < 100; i++) {
        dlistInsertEnd(&head, i);
    }
    assertBidirectionalIntegrity(head, 100);

    int x = 0;
    for (int count = 0; count < 100; count++) {
        dlistDeleteKey(&head, x);
        assertBidirectionalIntegrity(head, 99 - count);
        x = (x + 13) % 100;
    }

    assert(head == NULL);
    printf("[OK] Fase 2: estresse em lista dupla ((x+13)%%100 com checagem bidirecional)\n");
}

int main(void) {
    test_fase1_bordas_e_integridade();
    test_fase2_estresse();

    printf("Todos os testes do Modulo 5b passaram!\n");
    return 0;
}
