#ifndef FILA_H
#define FILA_H

typedef struct fila Fila;

Fila* fila_criar(int tamanho);
void fila_destruir(Fila* f);
int fila_vazia(Fila* f);
int fila_cheia(Fila* f);
void fila_enfileirar(Fila* f, int vertice);
int fila_desenfileirar(Fila* f);
int fila_primeiro(Fila* f);

#endif
