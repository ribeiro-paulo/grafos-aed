#include <stdlib.h>
#include "fila.h"

struct fila {
    int *elementos;
    int inicio;
    int fim;
    int tamanho;
    int quantidade;
};

Fila* fila_criar(int tamanho) {
    Fila* f = (Fila*)malloc(sizeof(Fila));
    if (f == NULL) return NULL;
    
    f->elementos = (int*)malloc(tamanho * sizeof(int));
    if (f->elementos == NULL) {
        free(f);
        return NULL;
    }
    
    f->tamanho = tamanho;
    f->inicio = 0;
    f->fim = -1;
    f->quantidade = 0;
    
    return f;
}

void fila_destruir(Fila* f) {
    if (f != NULL) {
        free(f->elementos);
        free(f);
    }
}

int fila_vazia(Fila* f) {
    return f->quantidade == 0;
}

int fila_cheia(Fila* f) {
    return f->quantidade == f->tamanho;
}

void fila_enfileirar(Fila* f, int vertice) {
    if (!fila_cheia(f)) {
        f->fim = (f->fim + 1) % f->tamanho;
        f->elementos[f->fim] = vertice;
        f->quantidade++;
    }
}

int fila_desenfileirar(Fila* f) {
    if (!fila_vazia(f)) {
        int valor = f->elementos[f->inicio];
        f->inicio = (f->inicio + 1) % f->tamanho;
        f->quantidade--;
        return valor;
    }
    return -1;
}

int fila_primeiro(Fila* f) {
    if (!fila_vazia(f)) {
        return f->elementos[f->inicio];
    }
    return -1;
}
