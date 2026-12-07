/*
 * Modulo 5a: Lista Simplesmente Ligada (node_t** head)
 *
 * Compilacao (Windows/MinGW):
 *   gcc -std=c11 -Wall -Wextra 05a_lista_simples.c -o 05a_lista_simples
 * Compilacao (Linux/WSL com sanitizers):
 *   gcc -std=c11 -Wall -Wextra -fsanitize=address,undefined 05a_lista_simples.c -o 05a_lista_simples
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct node_t {
    int data;
    struct node_t* next;
} node_t;

/*
 * Aloca um novo no na Heap, define data = val e inicializa next = NULL.
 * Retorno: ponteiro para o novo no (ou NULL se malloc falhar).
 */
node_t* nodeCreate(int val) {
    // TODO
    (void)val;
    return NULL;
}

/*
 * Libera a memoria de um unico no.
 * Caso de borda: ignore se node == NULL.
 */
void nodeFree(node_t* node) {
    // TODO
    (void)node;
}

/*
 * Retorna 1 se a lista estiver vazia (head == NULL); 0 caso contrario.
 */
int listIsEmpty(const node_t* head) {
    // TODO
    (void)head;
    return 0;
}

/*
 * Retorna o numero de nos da lista encadeada.
 */
int listLength(const node_t* head) {
    // TODO
    (void)head;
    return 0;
}

/*
 * Imprime todos os elementos da lista em ordem (ex.: "10 -> 20 -> NULL").
 */
void listPrint(const node_t* head) {
    // TODO
    (void)head;
}

/*
 * Insere um novo no com valor 'val' no INICIO da lista (atualiza *head).
 * Caso de borda: se head == NULL ou malloc falhar, nao faz nada.
 */
void listInsertStart(node_t** head, int val) {
    // TODO
    (void)head;
    (void)val;
}

/*
 * Insere um novo no com valor 'val' no FIM da lista.
 * Caso de borda: se a lista estiver vazia (*head == NULL), o novo no vira *head.
 */
void listInsertEnd(node_t** head, int val) {
    // TODO
    (void)head;
    (void)val;
}

/*
 * Remove o primeiro no da lista e libera sua memoria, atualizando *head.
 * Caso de borda: se head == NULL ou *head == NULL, nao faz nada.
 * Cuidado: salve (*head)->next antes de chamar nodeFree(*head).
 */
void listDeleteStart(node_t** head) {
    // TODO
    (void)head;
}

/*
 * Remove a PRIMEIRA ocorrencia de um no com data == val e libera sua memoria.
 * Casos de borda:
 * - Lista vazia (*head == NULL): nao faz nada.
 * - Remocao da cabeca (*head)->data == val: atualiza *head.
 * - Remocao do ultimo no ou de chave inexistente: deve manter a lista integra sem crash.
 */
void listDeleteKey(node_t** head, int val) {
    // TODO
    (void)head;
    (void)val;
}

/*
 * Libera todos os nos da lista e define *head = NULL.
 * Regra: salve curr->next antes de liberar curr para evitar use-after-free.
 */
void listFree(node_t** head) {
    // TODO
    (void)head;
}

/* ============================ BATERIA DE TESTES ============================ */

static void test_fase1_basico_e_bordas(void) {
    node_t* head = NULL;

    assert(listIsEmpty(head) == 1);
    assert(listLength(head) == 0);

    /* Remocoes em lista vazia nao podem falhar */
    listDeleteStart(&head);
    listDeleteKey(&head, 10);
    assert(listIsEmpty(head) == 1);

    /* Lista com 1 unico no: remover pela cabeca e por chave */
    listInsertStart(&head, 42);
    assert(listIsEmpty(head) == 0);
    assert(listLength(head) == 1);
    assert(head->data == 42);

    listDeleteKey(&head, 999); /* chave inexistente */
    assert(listLength(head) == 1);

    listDeleteKey(&head, 42);  /* remove unico no (cabeca) */
    assert(head == NULL);
    assert(listIsEmpty(head) == 1);

    /* Insercao no inicio e fim + remocao de cabeca, meio e cauda */
    listInsertEnd(&head, 10);
    listInsertEnd(&head, 20);
    listInsertEnd(&head, 30);
    listInsertStart(&head, 5);
    /* Lista esperada: 5 -> 10 -> 20 -> 30 */
    assert(listLength(head) == 4);
    assert(head->data == 5);

    listDeleteStart(&head);    /* remove 5 -> [10, 20, 30] */
    assert(head->data == 10);
    listDeleteKey(&head, 30);  /* remove ultimo no -> [10, 20] */
    assert(listLength(head) == 2);
    listDeleteKey(&head, 10);  /* remove cabeca -> [20] */
    assert(listLength(head) == 1);
    assert(head->data == 20);

    listFree(&head);
    assert(head == NULL);

    printf("[OK] Fase 1: casos basicos e bordas (vazia / 1 no / cabeca / cauda / inexistente)\n");
}

static void test_fase2_estresse(void) {
    node_t* head = NULL;

    for (int i = 0; i < 100; i++) {
        listInsertEnd(&head, i);
    }
    assert(listLength(head) == 100);

    /* Como gcd(13, 100) == 1, x = (x + 13) % 100 visita todos os 0..99 exatamente 1 vez */
    int x = 0;
    for (int count = 0; count < 100; count++) {
        listDeleteKey(&head, x);
        assert(listLength(head) == 99 - count);
        x = (x + 13) % 100;
    }

    assert(head == NULL);
    assert(listIsEmpty(head) == 1);

    printf("[OK] Fase 2: estresse (insercao 0..99 e remocao modular (x+13)%%100)\n");
}

int main(void) {
    test_fase1_basico_e_bordas();
    test_fase2_estresse();

    printf("Todos os testes do Modulo 5a passaram!\n");
    return 0;
}
