/*
 * Modulo 6: Grafos (Padrao Stanford GraphBase - gb_graph.h)
 *
 * Modelo de Memoria SGB:
 *   Graph.vertices ──▶ [ Vertex 0 | Vertex 1 | ... | Vertex n-1 ]
 *                          │
 *                          ▼ .arcs
 *                        Arc(tip=&vertices[v], len) ──▶ Arc(...) ──▶ NULL
 *
 * Compilacao (Windows/MinGW):
 *   gcc -std=c11 -Wall -Wextra 06_grafos_sgb.c -o 06_grafos_sgb
 * Compilacao (Linux/WSL com sanitizers):
 *   gcc -std=c11 -Wall -Wextra -fsanitize=address,undefined 06_grafos_sgb.c -o 06_grafos_sgb
 */

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct vertex_struct Vertex;
typedef struct arc_struct Arc;
typedef struct graph_struct Graph;

typedef union {
    Vertex* V;
    Arc* A;
    Graph* G;
    char* S;
    long I;
} util;

struct arc_struct {
    Vertex* tip;
    Arc* next;
    long len;
    util a;
    util b;
};

struct vertex_struct {
    Arc* arcs;
    char* name;
    util u;
    util v;
    util w;
    util x;
    util y;
    util z;
};

struct graph_struct {
    Vertex* vertices;
    long n;
    long m;
    char id[160];
    char util_types[15];
    util uu;
    util vv;
    util ww;
    util xx;
    util yy;
    util zz;
};

/*
 * Aloca um Graph com 'n' vertices zerados via calloc(n, sizeof(Vertex)).
 * Restricoes e casos de borda:
 * - Se n < 0, retorne NULL.
 * - Inicialize g->n = n e g->m = 0.
 * - Se n == 0, g->vertices deve ser NULL (sem chamar calloc(0, ...)).
 * - Se alguma alocacao falhar, libere o que ja foi alocado e retorne NULL.
 */
Graph* gCreate(int n) {
    // TODO
    (void)n;
    return NULL;
}

/*
 * Funcao auxiliar recomendada: adiciona um arco direcionado u -> v com peso 'len'
 * na lista de adjacencia de g->vertices[u], incrementando g->m.
 * Restricoes:
 * - Verifique se g != NULL e se 0 <= u < g->n e 0 <= v < g->n.
 * - Aloque Arc com malloc/calloc, defina a->tip = &g->vertices[v], a->len = len,
 *   insira no inicio de g->vertices[u].arcs e faca g->m++.
 */
void gAddArc(Graph* g, int u, int v, long len) {
    // TODO
    (void)g;
    (void)u;
    (void)v;
    (void)len;
}

/*
 * Imprime cada vertice i (0..g->n-1) e os indices de seus vizinhos usando
 * aritmetica de ponteiros: long idx = a->tip - g->vertices;
 * Caso de borda: ignore se g == NULL.
 */
void gPrint(const Graph* g) {
    // TODO
    (void)g;
}

/*
 * Cria um grafo poligono de 'n' vertices (ciclo nao direcionado C_n).
 * Cada vertice i conecta-se a:
 * - (i + 1) % n
 * - (i - 1 + n) % n   (ATENCAO ao modulo negativo em C: nunca use (i - 1) % n!)
 * Casos de borda:
 * - Se n < 3, retorne NULL (poligono minimo e triangulo, m = 2 * n arcos direcionados).
 */
Graph* gPolygonCreate(int n) {
    // TODO
    (void)n;
    return NULL;
}

/*
 * Cria um grafo completo de 'n' vertices (K_n, sem auto-lacos).
 * Cada vertice i conecta-se a todo j != i, resultando em g->m == n * (n - 1).
 * Casos de borda:
 * - Se n <= 0, retorne NULL. Para n == 1, g->n == 1 e g->m == 0.
 */
Graph* gCompleteCreate(int n) {
    // TODO
    (void)n;
    return NULL;
}

/*
 * Carrega um grafo a partir de um arquivo texto 'filename'.
 * Formato do arquivo:
 * - 1a linha: n m  (quantidade de vertices e quantidade de arcos direcionados)
 * - Proximas m linhas: u v len  (arco direcionado u -> v com peso len)
 * Restricoes e casos de borda:
 * - Se filename == NULL ou falhar ao abrir/ler, retorne NULL.
 * - Use gCreate(n) e gAddArc(g, u, v, len).
 * - Se encontrar indice invalido no arquivo, libere g com gFree(g), feche o arquivo e retorne NULL.
 */
Graph* gLoad(const char* filename) {
    // TODO
    (void)filename;
    return NULL;
}

/*
 * Libera toda a memoria do grafo 'g':
 * 1) Para cada vertice i, percorra e libere todos os Arc de g->vertices[i].arcs
 *    (salvando arc->next antes de free(arc)).
 * 2) Libere g->vertices.
 * 3) Libere g.
 * Caso de borda: ignore se g == NULL.
 */
void gFree(Graph* g) {
    // TODO
    (void)g;
}

/* ============================ BATERIA DE TESTES ============================ */

static int hasNeighbor(const Graph* g, int u, int v) {
    for (const Arc* a = g->vertices[u].arcs; a != NULL; a = a->next) {
        if ((int)(a->tip - g->vertices) == v) {
            return 1;
        }
    }
    return 0;
}

static int outDegree(const Graph* g, int u) {
    int deg = 0;
    for (const Arc* a = g->vertices[u].arcs; a != NULL; a = a->next) {
        deg++;
    }
    return deg;
}

static void test_fase1_create_e_poligono(void) {
    Graph* g0 = gCreate(4);
    assert(g0 != NULL);
    assert(g0->n == 4 && g0->m == 0);
    for (int i = 0; i < 4; i++) {
        assert(g0->vertices[i].arcs == NULL);
    }
    gFree(g0);

    assert(gPolygonCreate(2) == NULL);

    Graph* poly = gPolygonCreate(5);
    assert(poly != NULL);
    assert(poly->n == 5);
    assert(poly->m == 10); /* 2 arcos direcionados por vertice */

    /* Pegadinha do modulo negativo: vertice 0 deve ligar com 1 e 4 (n - 1) */
    assert(outDegree(poly, 0) == 2);
    assert(hasNeighbor(poly, 0, 1) == 1);
    assert(hasNeighbor(poly, 0, 4) == 1);
    assert(hasNeighbor(poly, 0, 0) == 0);

    for (int i = 0; i < 5; i++) {
        assert(outDegree(poly, i) == 2);
        assert(hasNeighbor(poly, i, (i + 1) % 5) == 1);
        assert(hasNeighbor(poly, i, (i - 1 + 5) % 5) == 1);
    }

    gFree(poly);
    printf("[OK] Fase 1: gCreate e gPolygonCreate (modulo nao negativo)\n");
}

static void test_fase2_completo(void) {
    Graph* k1 = gCompleteCreate(1);
    assert(k1 != NULL);
    assert(k1->n == 1 && k1->m == 0);
    assert(outDegree(k1, 0) == 0);
    gFree(k1);

    int n = 5;
    Graph* k5 = gCompleteCreate(n);
    assert(k5 != NULL);
    assert(k5->n == n);
    assert(k5->m == n * (n - 1));

    for (int i = 0; i < n; i++) {
        assert(outDegree(k5, i) == n - 1);
        assert(hasNeighbor(k5, i, i) == 0); /* sem auto-lacos */
        for (int j = 0; j < n; j++) {
            if (i != j) {
                assert(hasNeighbor(k5, i, j) == 1);
            }
        }
    }

    gFree(k5);
    printf("[OK] Fase 2: gCompleteCreate (m = n*(n-1) e sem auto-lacos)\n");
}

static void test_fase3_load_e_free(void) {
    const char* tmp = "tmp_revisao_p3_graph.txt";
    FILE* f = fopen(tmp, "w");
    assert(f != NULL);
    fprintf(f, "4 5\n");
    fprintf(f, "0 1 10\n");
    fprintf(f, "0 2 20\n");
    fprintf(f, "1 3 30\n");
    fprintf(f, "2 3 40\n");
    fprintf(f, "3 0 50\n");
    fclose(f);

    Graph* g = gLoad(tmp);
    remove(tmp);

    assert(g != NULL);
    assert(g->n == 4 && g->m == 5);
    assert(hasNeighbor(g, 0, 1) == 1);
    assert(hasNeighbor(g, 0, 2) == 1);
    assert(hasNeighbor(g, 1, 3) == 1);
    assert(hasNeighbor(g, 2, 3) == 1);
    assert(hasNeighbor(g, 3, 0) == 1);
    assert(hasNeighbor(g, 1, 0) == 0);

    gFree(g);
    assert(gLoad("arquivo_inexistente_999.txt") == NULL);

    printf("[OK] Fase 3: gLoad e gFree\n");
}

int main(void) {
    test_fase1_create_e_poligono();
    test_fase2_completo();
    test_fase3_load_e_free();

    printf("Todos os testes do Modulo 6 passaram!\n");
    return 0;
}
