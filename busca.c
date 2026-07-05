#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "busca.h"
#include "fila.h"
#include "pilha.h"

// ============== BFS ==============

ArvoreBFS* bfs(Grafo* g, int origem) {
    int num_v = grafo_num_vertices(g);
    
    ArvoreBFS* arvore = (ArvoreBFS*)malloc(sizeof(ArvoreBFS));
    if (arvore == NULL) return NULL;
    
    arvore->pai = (int*)malloc(num_v * sizeof(int));
    arvore->nivel = (int*)malloc(num_v * sizeof(int));
    
    if (arvore->pai == NULL || arvore->nivel == NULL) {
        free(arvore->pai);
        free(arvore->nivel);
        free(arvore);
        return NULL;
    }
    
    for (int i = 0; i < num_v; i++) {
        arvore->pai[i] = -1;
        arvore->nivel[i] = -1;
    }
    
    Fila* f = fila_criar(num_v);
    if (f == NULL) {
        free(arvore->pai);
        free(arvore->nivel);
        free(arvore);
        return NULL;
    }
    
    fila_enfileirar(f, origem);
    arvore->nivel[origem] = 0;
    
    while (!fila_vazia(f)) {
        int u = fila_desenfileirar(f);
        
        int tam;
        int* adj = grafo_obter_adjacentes(g, u, &tam);
        
        for (int i = 0; i < tam; i++) {
            int v = adj[i];
            if (arvore->nivel[v] == -1) {
                arvore->nivel[v] = arvore->nivel[u] + 1;
                arvore->pai[v] = u;
                fila_enfileirar(f, v);
            }
        }
        
        free(adj);
    }
    
    fila_destruir(f);
    return arvore;
}

void arvore_bfs_imprimir(ArvoreBFS* arvore, int num_vertices) {
    printf("Arvore BFS:\n");
    for (int i = 0; i < num_vertices; i++) {
        if (arvore->pai[i] != -1) {
            printf("%d -> %d\n", arvore->pai[i], i);
        }
    }
}

void arvore_bfs_destruir(ArvoreBFS* arvore) {
    if (arvore != NULL) {
        free(arvore->pai);
        free(arvore->nivel);
        free(arvore);
    }
}

// ============== DFS ==============

static void dfs_visitador(Grafo* g, int u, int* visitado, int* sequencia, int* indice) {
    visitado[u] = 1;
    sequencia[(*indice)++] = u;
    
    int tam;
    int* adj = grafo_obter_adjacentes(g, u, &tam);
    
    for (int i = 0; i < tam; i++) {
        int v = adj[i];
        if (!visitado[v]) {
            dfs_visitador(g, v, visitado, sequencia, indice);
        }
    }
    
    free(adj);
}

int* dfs(Grafo* g, int origem, int* tam) {
    int num_v = grafo_num_vertices(g);
    
    int* visitado = (int*)malloc(num_v * sizeof(int));
    int* sequencia = (int*)malloc(num_v * sizeof(int));
    
    if (visitado == NULL || sequencia == NULL) {
        free(visitado);
        free(sequencia);
        *tam = 0;
        return NULL;
    }
    
    for (int i = 0; i < num_v; i++) {
        visitado[i] = 0;
    }
    
    int indice = 0;
    dfs_visitador(g, origem, visitado, sequencia, &indice);
    
    free(visitado);
    *tam = indice;
    
    return sequencia;
}

void dfs_destruir(int* sequencia) {
    free(sequencia);
}

// ============== TODOS OS CAMINHOS ==============

static void encontrar_caminhos(Grafo* g, int u, int* visitado, int* caminho,
                               int comprimento, int num_v, 
                               SequenciaVertices** caminhos, int* num_caminhos) {
    visitado[u] = 1;
    caminho[comprimento] = u;
    comprimento++;
    
    // Se visitou todos os vértices
    if (comprimento == num_v) {
        // Aloca espaço para um novo caminho
        SequenciaVertices* novo_caminho = (SequenciaVertices*)malloc(sizeof(SequenciaVertices));
        if (novo_caminho == NULL) return;
        
        novo_caminho->vertices = (int*)malloc(comprimento * sizeof(int));
        if (novo_caminho->vertices == NULL) {
            free(novo_caminho);
            return;
        }
        
        memcpy(novo_caminho->vertices, caminho, comprimento * sizeof(int));
        novo_caminho->tamanho = comprimento;
        
        (*caminhos)[*num_caminhos] = *novo_caminho;
        (*num_caminhos)++;
        
        visitado[u] = 0;
        return;
    }
    
    // Explora adjacentes
    int tam;
    int* adj = grafo_obter_adjacentes(g, u, &tam);
    
    for (int i = 0; i < tam; i++) {
        int v = adj[i];
        if (!visitado[v]) {
            encontrar_caminhos(g, v, visitado, caminho, comprimento,
                             num_v, caminhos, num_caminhos);
        }
    }
    
    free(adj);
    visitado[u] = 0;
}

ResultadoCaminhos* todos_caminhos(Grafo* g, int origem) {
    int num_v = grafo_num_vertices(g);
    
    // Calcula o número máximo de caminhos (fatorial do número de vértices)
    int max_caminhos = 1;
    for (int i = 1; i <= num_v; i++) {
        max_caminhos *= i;
    }
    
    ResultadoCaminhos* resultado = (ResultadoCaminhos*)malloc(sizeof(ResultadoCaminhos));
    if (resultado == NULL) return NULL;
    
    SequenciaVertices* caminhos = (SequenciaVertices*)malloc(max_caminhos * sizeof(SequenciaVertices));
    if (caminhos == NULL) {
        free(resultado);
        return NULL;
    }
    
    int* visitado = (int*)malloc(num_v * sizeof(int));
    int* caminho = (int*)malloc(num_v * sizeof(int));
    
    if (visitado == NULL || caminho == NULL) {
        free(visitado);
        free(caminho);
        free(caminhos);
        free(resultado);
        return NULL;
    }
    
    for (int i = 0; i < num_v; i++) {
        visitado[i] = 0;
    }
    
    int num_caminhos = 0;
    encontrar_caminhos(g, origem, visitado, caminho, 0, num_v, 
                      &caminhos, &num_caminhos);
    
    resultado->sequencias = caminhos;
    resultado->num_sequencias = num_caminhos;
    
    free(visitado);
    free(caminho);
    
    return resultado;
}

void resultado_caminhos_destruir(ResultadoCaminhos* resultado) {
    if (resultado != NULL) {
        for (int i = 0; i < resultado->num_sequencias; i++) {
            free(resultado->sequencias[i].vertices);
        }
        free(resultado->sequencias);
        free(resultado);
    }
}

void resultado_caminhos_imprimir(ResultadoCaminhos* resultado) {
    printf("Todos os caminhos encontrados:\n");
    for (int i = 0; i < resultado->num_sequencias; i++) {
        printf("Caminho %d: ", i + 1);
        for (int j = 0; j < resultado->sequencias[i].tamanho; j++) {
            if (j > 0) printf(" -> ");
            printf("%d", resultado->sequencias[i].vertices[j]);
        }
        printf("\n");
    }
    printf("Total de caminhos: %d\n", resultado->num_sequencias);
}

// ============== DETECÇÃO DE CICLOS ==============

static int dfs_ciclo(Grafo* g, int u, int pai, int* visitado, int* ciclo,
                     int* ciclo_encontrado, int* ciclo_tam) {
    visitado[u] = 1;
    
    int tam;
    int* adj = grafo_obter_adjacentes(g, u, &tam);
    
    for (int i = 0; i < tam; i++) {
        int v = adj[i];
        
        if (!visitado[v]) {
            if (dfs_ciclo(g, v, u, visitado, ciclo, ciclo_encontrado, ciclo_tam)) {
                free(adj);
                return 1;
            }
        } else if (v != pai) {
            // Encontrou um ciclo (volta para um vértice visitado que não é o pai)
            *ciclo_encontrado = 1;
            *ciclo_tam = 2;
            ciclo[0] = u;
            ciclo[1] = v;
            free(adj);
            return 1;
        }
    }
    
    free(adj);
    return 0;
}

int detectar_ciclo(Grafo* g, int* ciclo_vertices, int* ciclo_tam) {
    int num_v = grafo_num_vertices(g);
    int* visitado = (int*)malloc(num_v * sizeof(int));
    
    if (visitado == NULL) {
        *ciclo_tam = 0;
        return 0;
    }
    
    for (int i = 0; i < num_v; i++) {
        visitado[i] = 0;
    }
    
    int ciclo_encontrado = 0;
    
    for (int i = 0; i < num_v; i++) {
        if (!visitado[i]) {
            int temp_ciclo_tam = 0;
            if (dfs_ciclo(g, i, -1, visitado, ciclo_vertices, &ciclo_encontrado, &temp_ciclo_tam)) {
                *ciclo_tam = temp_ciclo_tam;
                free(visitado);
                return 1;
            }
        }
    }
    
    free(visitado);
    *ciclo_tam = 0;
    return 0;
}

void imprimir_ciclo(int* ciclo, int tamanho) {
    if (tamanho > 0) {
        for (int i = 0; i < tamanho; i++) {
            if (i > 0) printf(" -> ");
            printf("%d", ciclo[i]);
        }
        printf(" -> %d\n", ciclo[0]);
    }
}
