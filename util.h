#ifndef UTIL_H
#define UTIL_H

#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 199309L
#endif

#include <time.h>
#include "grafo.h"

// Geração de grafos
Grafo* gerar_grafo_conexo(int num_vertices, int percentual_conectividade);
Grafo* gerar_grafo_sem_ciclos(int num_vertices);

// Medição de tempo
double obter_tempo_ms();
double medir_tempo_entre(struct timespec inicio, struct timespec fim);

// Impressão formatada
void imprimir_info_grafo(Grafo* g, int percentual);

#endif
