#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "grafo.h"
#include "fila.h"
#include "pilha.h"
#include "busca.h"
#include "util.h"

#define NUM_EXECUCOES 10
#define NUM_VERTICES_PEQUENO 7
#define NUM_VERTICES_MEDIO 50

typedef struct {
    int conectividade;
    double tempo_bfs;
    double tempo_dfs;
} ResultadoDesempenho;

// ============ QUESTÃO 1: Geração de Grafos ============
void questao_1() {
        printf("QUESTÃO 1: GERAÇÃO DE GRAFOS CONEXOS\n");
    
    int conectividades[] = {25, 50, 75, 100};
    
    for (int c = 0; c < 4; c++) {
        int conectividade = conectividades[c];
        Grafo* g = gerar_grafo_conexo(NUM_VERTICES_MEDIO, conectividade);
        
        if (g != NULL) {
            imprimir_info_grafo(g, conectividade);
            grafo_destruir(g);
        }
    }
}

// ============ QUESTÃO 2: BFS ============
void questao_2() {
        printf("QUESTÃO 2: BUSCA EM LARGURA (BFS)\n");
    
    int conectividades[] = {25, 50, 75, 100};
    ResultadoDesempenho resultados[4];
    
    for (int c = 0; c < 4; c++) {
        int conectividade = conectividades[c];
        
            printf("BFS - Conectividade %d%%\n", conectividade);
        
        Grafo* g = gerar_grafo_conexo(NUM_VERTICES_MEDIO, conectividade);
        if (g == NULL) continue;
        
            printf("Origem: 0\n");
        
        // Primeira execução para mostrar a árvore
        ArvoreBFS* arvore = bfs(g, 0);
        if (arvore != NULL) {
            arvore_bfs_imprimir(arvore, grafo_num_vertices(g));
            arvore_bfs_destruir(arvore);
        }
        
        // 10 execuções para medir tempo
            printf("Medições de tempo:\n");
        double tempos_bfs[NUM_EXECUCOES];
        
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            struct timespec inicio, fim;
            
            clock_gettime(CLOCK_MONOTONIC, &inicio);
            ArvoreBFS* temp = bfs(g, 0);
            clock_gettime(CLOCK_MONOTONIC, &fim);
            
            double tempo = medir_tempo_entre(inicio, fim);
            tempos_bfs[i] = tempo;
            
            printf("Execução %2d: %.6f s\n", i + 1, tempo);
            
            if (temp != NULL) {
                arvore_bfs_destruir(temp);
            }
        }
        
        // Calcula a média
        double media_bfs = 0;
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            media_bfs += tempos_bfs[i];
        }
        media_bfs /= NUM_EXECUCOES;
        
            printf("Tempo médio: %.6f s\n", media_bfs);
        
        resultados[c].conectividade = conectividade;
        resultados[c].tempo_bfs = media_bfs;
        
        grafo_destruir(g);
    }
    
    // Salva os resultados para comparação posterior
    printf("Conectividade | Tempo Médio (s)\n");
    for (int i = 0; i < 4; i++) {
        printf("     %3d%%     | %.6f\n", resultados[i].conectividade, resultados[i].tempo_bfs);
    }
}

// ============ QUESTÃO 3: DFS ============
void questao_3() {
        printf("QUESTÃO 3: BUSCA EM PROFUNDIDADE (DFS)\n");
    
    int conectividades[] = {25, 50, 75, 100};
    ResultadoDesempenho resultados[4];
    
    for (int c = 0; c < 4; c++) {
        int conectividade = conectividades[c];
        
            printf("DFS - Conectividade %d%%\n", conectividade);
        
        Grafo* g = gerar_grafo_conexo(NUM_VERTICES_MEDIO, conectividade);
        if (g == NULL) continue;
        
        // Primeira execução para mostrar a sequência
        int tam;
        int* seq = dfs(g, 0, &tam);
        
            printf("Sequência de vértices visitados:\n");
        if (seq != NULL) {
            for (int i = 0; i < tam; i++) {
                if (i > 0) printf(" -> ");
                printf("%d", seq[i]);
            }
            printf("\n");
        }
        
        // 10 execuções para medir tempo
            printf("Medições de tempo:\n");
        double tempos_dfs[NUM_EXECUCOES];
        
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            struct timespec inicio, fim;
            
            clock_gettime(CLOCK_MONOTONIC, &inicio);
            int* temp_seq = dfs(g, 0, &tam);
            clock_gettime(CLOCK_MONOTONIC, &fim);
            
            double tempo = medir_tempo_entre(inicio, fim);
            tempos_dfs[i] = tempo;
            
            printf("Execução %2d: %.6f s\n", i + 1, tempo);
            
            if (temp_seq != NULL) {
                dfs_destruir(temp_seq);
            }
        }
        
        // Calcula a média
        double media_dfs = 0;
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            media_dfs += tempos_dfs[i];
        }
        media_dfs /= NUM_EXECUCOES;
        
            printf("Tempo médio: %.6f s\n", media_dfs);
        
        resultados[c].conectividade = conectividade;
        resultados[c].tempo_dfs = media_dfs;
        
        if (seq != NULL) {
            dfs_destruir(seq);
        }
        
        grafo_destruir(g);
    }
    
    // Resumo DFS
    printf("Conectividade | Tempo Médio (s)\n");
    for (int i = 0; i < 4; i++) {
        printf("     %3d%%     | %.6f\n", resultados[i].conectividade, resultados[i].tempo_dfs);
    }
}

// ============ QUESTÃO 4: Todos os Caminhos ============
void questao_4() {
        printf("QUESTÃO 4: TODOS OS CAMINHOS (DFS)\n");
    
    int conectividades[] = {50, 100};
    
    for (int c = 0; c < 2; c++) {
        int conectividade = conectividades[c];
        
            printf("Grafos de %d vértices - Conectividade %d%%\n",
                   NUM_VERTICES_PEQUENO, conectividade);
        
        Grafo* g = gerar_grafo_conexo(NUM_VERTICES_PEQUENO, conectividade);
        if (g == NULL) continue;
        
        imprimir_info_grafo(g, conectividade);
        
        ResultadoCaminhos* caminhos = todos_caminhos(g, 0);
        if (caminhos != NULL) {
            resultado_caminhos_imprimir(caminhos);
            resultado_caminhos_destruir(caminhos);
        }
        
        grafo_destruir(g);
    }
}

// ============ QUESTÃO 5: Detecção de Ciclos ============
void questao_5() {
        printf("QUESTÃO 5: DETECÇÃO DE CICLOS\n");
    
    // Teste 1: Grafos com ciclos
        printf("TESTES COM CICLOS\n");
    
    int conectividades[] = {50, 75, 100};
    int tamanhos[] = {10, 15, 20};
    
    for (int t = 0; t < 3; t++) {
        for (int c = 0; c < 3; c++) {
            int num_v = tamanhos[t];
            int conectividade = conectividades[c];
            
            Grafo* g = gerar_grafo_conexo(num_v, conectividade);
            if (g == NULL) continue;
            
                printf("Grafo com %d vértices e %d%% conectividade:\n", num_v, conectividade);
            printf("Arestas: %d\n", grafo_num_arestas(g));
            
            int ciclo[100];
            int ciclo_tam = 0;
            
            if (detectar_ciclo(g, ciclo, &ciclo_tam)) {
                printf("Status: POSSUI CICLO\n");
                printf("Ciclo encontrado: ");
                imprimir_ciclo(ciclo, ciclo_tam);
            } else {
                printf("Status: SEM CICLO\n");
            }
            
            grafo_destruir(g);
        }
    }
    
    // Teste 2: Grafos sem ciclos (árvores)
        printf("TESTES SEM CICLOS (ÁRVORES)\n");
    
    int tamanhos_arvore[] = {10, 15, 20};
    
    for (int i = 0; i < 3; i++) {
        Grafo* g = gerar_grafo_sem_ciclos(tamanhos_arvore[i]);
        
            printf("Árvore com %d vértices:\n", tamanhos_arvore[i]);
        printf("Arestas: %d\n", grafo_num_arestas(g));
        
        int ciclo[100];
        int ciclo_tam = 0;
        
        if (detectar_ciclo(g, ciclo, &ciclo_tam)) {
            printf("Status: POSSUI CICLO\n");
            printf("Ciclo encontrado: ");
            imprimir_ciclo(ciclo, ciclo_tam);
        } else {
            printf("Status: SEM CICLO\n");
        }
        
        grafo_destruir(g);
    }
}

// ============ ANÁLISE COMPARATIVA ============
void analise_comparativa() {
        printf("ANÁLISE COMPARATIVA: BFS vs DFS\n");
    
    int conectividades[] = {25, 50, 75, 100};
    
        printf("Tabela Comparativa de Desempenho:\n");
    printf("Conectividade | Tempo BFS (s) | Tempo DFS (s) | Diferença (%%)\n");\
    
    double tempo_bfs_total[4] = {0};
    double tempo_dfs_total[4] = {0};
    
    for (int c = 0; c < 4; c++) {
        Grafo* g = gerar_grafo_conexo(NUM_VERTICES_MEDIO, conectividades[c]);
        if (g == NULL) continue;
        
        // Mede BFS
        struct timespec inicio, fim;
        clock_gettime(CLOCK_MONOTONIC, &inicio);
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            ArvoreBFS* a = bfs(g, 0);
            arvore_bfs_destruir(a);
        }
        clock_gettime(CLOCK_MONOTONIC, &fim);
        tempo_bfs_total[c] = medir_tempo_entre(inicio, fim) / NUM_EXECUCOES;
        
        // Mede DFS
        int tam;
        clock_gettime(CLOCK_MONOTONIC, &inicio);
        for (int i = 0; i < NUM_EXECUCOES; i++) {
            int* seq = dfs(g, 0, &tam);
            dfs_destruir(seq);
        }
        clock_gettime(CLOCK_MONOTONIC, &fim);
        tempo_dfs_total[c] = medir_tempo_entre(inicio, fim) / NUM_EXECUCOES;
        
        double diferenca = ((tempo_bfs_total[c] - tempo_dfs_total[c]) / tempo_bfs_total[c]) * 100;
        
        printf("    %3d%%     | %.8f | %.8f | %+6.2f\n",
               conectividades[c], tempo_bfs_total[c], tempo_dfs_total[c], diferenca);
        
        grafo_destruir(g);
    }
    
    
}

int main() {
    
    srand(time(NULL));
    
    // Executa todas as questões
    questao_1();
    questao_2();
    questao_3();
    questao_4();
    questao_5();
    analise_comparativa();
    
    printf("\n");
    return 0;
}
