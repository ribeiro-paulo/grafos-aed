#include <stdlib.h>
#include "pilha.h"

struct pilha {
    int *elementos;
    int topo;
    int tamanho;
};

Pilha* pilha_criar(int tamanho) {
    Pilha* p = (Pilha*)malloc(sizeof(Pilha));
    if (p == NULL) return NULL;
    
    p->elementos = (int*)malloc(tamanho * sizeof(int));
    if (p->elementos == NULL) {
        free(p);
        return NULL;
    }
    
    p->tamanho = tamanho;
    p->topo = -1;
    
    return p;
}

void pilha_destruir(Pilha* p) {
    if (p != NULL) {
        free(p->elementos);
        free(p);
    }
}

int pilha_vazia(Pilha* p) {
    return p->topo == -1;
}

int pilha_cheia(Pilha* p) {
    return p->topo == p->tamanho - 1;
}

void pilha_empilhar(Pilha* p, int vertice) {
    if (!pilha_cheia(p)) {
        p->topo++;
        p->elementos[p->topo] = vertice;
    }
}

int pilha_desempilhar(Pilha* p) {
    if (!pilha_vazia(p)) {
        return p->elementos[p->topo--];
    }
    return -1;
}

int pilha_topo(Pilha* p) {
    if (!pilha_vazia(p)) {
        return p->elementos[p->topo];
    }
    return -1;
}
