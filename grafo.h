#ifndef GRAFO_H
#define GRAFO_H

typedef struct grafo Grafo;
typedef struct aresta {
    int origem;
    int destino;
} Aresta;

Grafo* grafo_criar(int num_vertices);
void grafo_destruir(Grafo* g);
void grafo_adicionar_aresta(Grafo* g, int u, int v);
int grafo_existe_aresta(Grafo* g, int u, int v);
int* grafo_obter_adjacentes(Grafo* g, int u, int* tam);
int grafo_num_vertices(Grafo* g);
int grafo_num_arestas(Grafo* g);
int grafo_grau(Grafo* g, int u);
int grafo_conexo(Grafo* g);
void grafo_imprimir(Grafo* g);
void grafo_imprimir_matriz(Grafo* g);
int** grafo_obter_matriz_adjacencia(Grafo* g);

#endif
