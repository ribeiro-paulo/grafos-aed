#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <math.h>
#include "util.h"
#include "fila.h"

// BFS para verificar conexidade
static int eh_conexo(Grafo* g) {
    return grafo_conexo(g);
}

Grafo* gerar_grafo_conexo(int num_vertices, int percentual_conectividade) {
    Grafo* g = grafo_criar(num_vertices);
    if (g == NULL) return NULL;
    
    // Número máximo de arestas em um grafo simples não direcionado
    int max_arestas = (num_vertices * (num_vertices - 1)) / 2;
    int num_arestas_alvo = (max_arestas * percentual_conectividade) / 100;
    
    // Primeiro, cria uma árvore geradora (garante conexidade)
    srand(time(NULL) + rand());
    
    for (int i = 0; i < num_vertices - 1; i++) {
        grafo_adicionar_aresta(g, i, i + 1);
    }
    
    // Adiciona mais arestas até atingir o percentual desejado
    while (grafo_num_arestas(g) < num_arestas_alvo) {
        int u = rand() % num_vertices;
        int v = rand() % num_vertices;
        
        if (u != v && !grafo_existe_aresta(g, u, v)) {
            grafo_adicionar_aresta(g, u, v);
        }
    }
    
    // Verifica se o grafo é realmente conexo
    if (!eh_conexo(g)) {
        grafo_destruir(g);
        // Tenta novamente
        return gerar_grafo_conexo(num_vertices, percentual_conectividade);
    }
    
    return g;
}

Grafo* gerar_grafo_sem_ciclos(int num_vertices) {
    Grafo* g = grafo_criar(num_vertices);
    if (g == NULL) return NULL;
    
    // Cria uma árvore (grafo acíclico e conexo)
    for (int i = 0; i < num_vertices - 1; i++) {
        grafo_adicionar_aresta(g, i, i + 1);
    }
    
    return g;
}

double medir_tempo_entre(struct timespec inicio, struct timespec fim) {
    long segundos = fim.tv_sec - inicio.tv_sec;
    long nanosegundos = fim.tv_nsec - inicio.tv_nsec;
    
    if (nanosegundos < 0) {
        segundos--;
        nanosegundos += 1000000000;
    }
    
    return (double)segundos + (double)nanosegundos / 1000000000.0;
}

double obter_tempo_ms() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1000.0 + ts.tv_nsec / 1000000.0;
}

void imprimir_info_grafo(Grafo* g, int percentual) {
    printf("GRAFO GERADO\n");
    printf("Vértices: %d\n", grafo_num_vertices(g));
    printf("Arestas: %d\n", grafo_num_arestas(g));
    printf("Conectividade: %d%%\n", percentual);
    
    printf("Lista de adjacência:\n");
    grafo_imprimir(g);
    
    printf("\nStatus:\n");
    if (grafo_conexo(g)) {
        printf("✓ Grafo conexo\n");
    } else {
        printf("✗ Grafo desconexo\n");
    }
}
