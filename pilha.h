#ifndef PILHA_H
#define PILHA_H

typedef struct pilha Pilha;

Pilha* pilha_criar(int tamanho);
void pilha_destruir(Pilha* p);
int pilha_vazia(Pilha* p);
int pilha_cheia(Pilha* p);
void pilha_empilhar(Pilha* p, int vertice);
int pilha_desempilhar(Pilha* p);
int pilha_topo(Pilha* p);

#endif
