#include <stdlib.h>
#include <stdio.h>
#include "grafo.h"
#include "fila.h"

typedef struct no_lista {
    int vertice;
    struct no_lista* proximo;
} NoLista;

struct grafo {
    int num_vertices;
    int num_arestas;
    NoLista** lista_adj;
};

Grafo* grafo_criar(int num_vertices) {
    Grafo* g = (Grafo*)malloc(sizeof(Grafo));
    if (g == NULL) return NULL;
    
    g->num_vertices = num_vertices;
    g->num_arestas = 0;
    g->lista_adj = (NoLista**)malloc(num_vertices * sizeof(NoLista*));
    
    if (g->lista_adj == NULL) {
        free(g);
        return NULL;
    }
    
    for (int i = 0; i < num_vertices; i++) {
        g->lista_adj[i] = NULL;
    }
    
    return g;
}

void grafo_destruir(Grafo* g) {
    if (g != NULL) {
        for (int i = 0; i < g->num_vertices; i++) {
            NoLista* temp = g->lista_adj[i];
            while (temp != NULL) {
                NoLista* prox = temp->proximo;
                free(temp);
                temp = prox;
            }
        }
        free(g->lista_adj);
        free(g);
    }
}

static NoLista* criar_no(int vertice) {
    NoLista* no = (NoLista*)malloc(sizeof(NoLista));
    if (no == NULL) return NULL;
    no->vertice = vertice;
    no->proximo = NULL;
    return no;
}

void grafo_adicionar_aresta(Grafo* g, int u, int v) {
    if (u < 0 || u >= g->num_vertices || v < 0 || v >= g->num_vertices) {
        return;
    }
    
    // Verifica se a aresta já existe
    if (grafo_existe_aresta(g, u, v)) {
        return;
    }
    
    // Adiciona v à lista de adjacência de u
    NoLista* novo = criar_no(v);
    if (novo != NULL) {
        novo->proximo = g->lista_adj[u];
        g->lista_adj[u] = novo;
    }
    
    // Adiciona u à lista de adjacência de v (grafo não direcionado)
    novo = criar_no(u);
    if (novo != NULL) {
        novo->proximo = g->lista_adj[v];
        g->lista_adj[v] = novo;
    }
    
    g->num_arestas++;
}

int grafo_existe_aresta(Grafo* g, int u, int v) {
    if (u < 0 || u >= g->num_vertices || v < 0 || v >= g->num_vertices) {
        return 0;
    }
    
    NoLista* temp = g->lista_adj[u];
    while (temp != NULL) {
        if (temp->vertice == v) {
            return 1;
        }
        temp = temp->proximo;
    }
    return 0;
}

int* grafo_obter_adjacentes(Grafo* g, int u, int* tam) {
    if (u < 0 || u >= g->num_vertices) {
        *tam = 0;
        return NULL;
    }
    
    int count = 0;
    NoLista* temp = g->lista_adj[u];
    while (temp != NULL) {
        count++;
        temp = temp->proximo;
    }
    
    *tam = count;
    if (count == 0) return NULL;
    
    int* adjacentes = (int*)malloc(count * sizeof(int));
    if (adjacentes == NULL) return NULL;
    
    temp = g->lista_adj[u];
    int i = 0;
    while (temp != NULL) {
        adjacentes[i++] = temp->vertice;
        temp = temp->proximo;
    }
    
    return adjacentes;
}

int grafo_num_vertices(Grafo* g) {
    return g->num_vertices;
}

int grafo_num_arestas(Grafo* g) {
    return g->num_arestas;
}

int grafo_grau(Grafo* g, int u) {
    if (u < 0 || u >= g->num_vertices) {
        return 0;
    }
    
    int grau = 0;
    NoLista* temp = g->lista_adj[u];
    while (temp != NULL) {
        grau++;
        temp = temp->proximo;
    }
    return grau;
}

int grafo_conexo(Grafo* g) {
    if (g->num_vertices == 0) return 1;
    
    int* visitado = (int*)malloc(g->num_vertices * sizeof(int));
    if (visitado == NULL) return 0;
    
    for (int i = 0; i < g->num_vertices; i++) {
        visitado[i] = 0;
    }
    
    // BFS a partir do vértice 0
    Fila* f = fila_criar(g->num_vertices);
    if (f == NULL) {
        free(visitado);
        return 0;
    }
    
    fila_enfileirar(f, 0);
    visitado[0] = 1;
    int visitados = 1;
    
    while (!fila_vazia(f)) {
        int u = fila_desenfileirar(f);
        
        int tam;
        int* adj = grafo_obter_adjacentes(g, u, &tam);
        for (int i = 0; i < tam; i++) {
            int v = adj[i];
            if (!visitado[v]) {
                visitado[v] = 1;
                visitados++;
                fila_enfileirar(f, v);
            }
        }
        free(adj);
    }
    
    fila_destruir(f);
    int conexo = (visitados == g->num_vertices);
    free(visitado);
    
    return conexo;
}

void grafo_imprimir(Grafo* g) {
    for (int i = 0; i < g->num_vertices; i++) {
        printf("%d -> ", i);
        NoLista* temp = g->lista_adj[i];
        while (temp != NULL) {
            printf("%d ", temp->vertice);
            temp = temp->proximo;
        }
        printf("\n");
    }
}

void grafo_imprimir_matriz(Grafo* g) {
    printf("    ");
    for (int i = 0; i < g->num_vertices; i++) {
        printf("%2d ", i);
    }
    printf("\n");
    
    for (int i = 0; i < g->num_vertices; i++) {
        printf("%2d: ", i);
        for (int j = 0; j < g->num_vertices; j++) {
            if (grafo_existe_aresta(g, i, j)) {
                printf(" 1 ");
            } else {
                printf(" 0 ");
            }
        }
        printf("\n");
    }
}

int** grafo_obter_matriz_adjacencia(Grafo* g) {
    int** matriz = (int**)malloc(g->num_vertices * sizeof(int*));
    if (matriz == NULL) return NULL;
    
    for (int i = 0; i < g->num_vertices; i++) {
        matriz[i] = (int*)malloc(g->num_vertices * sizeof(int));
        if (matriz[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matriz[j]);
            }
            free(matriz);
            return NULL;
        }
        
        for (int j = 0; j < g->num_vertices; j++) {
            matriz[i][j] = grafo_existe_aresta(g, i, j) ? 1 : 0;
        }
    }
    
    return matriz;
}
