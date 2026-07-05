#ifndef BUSCA_H
#define BUSCA_H

#include "grafo.h"

typedef struct {
    int* vertices;
    int tamanho;
} SequenciaVertices;

typedef struct {
    SequenciaVertices* sequencias;
    int num_sequencias;
} ResultadoCaminhos;

typedef struct {
    int* pai;
    int* nivel;
} ArvoreBFS;

// BFS
ArvoreBFS* bfs(Grafo* g, int origem);
void arvore_bfs_imprimir(ArvoreBFS* arvore, int num_vertices);
void arvore_bfs_destruir(ArvoreBFS* arvore);

// DFS
int* dfs(Grafo* g, int origem, int* tam);
void dfs_destruir(int* sequencia);

// Todos os caminhos
ResultadoCaminhos* todos_caminhos(Grafo* g, int origem);
void resultado_caminhos_destruir(ResultadoCaminhos* resultado);
void resultado_caminhos_imprimir(ResultadoCaminhos* resultado);

// Detecção de ciclos
int detectar_ciclo(Grafo* g, int* ciclo_vertices, int* ciclo_tam);
void imprimir_ciclo(int* ciclo, int tamanho);

#endif
