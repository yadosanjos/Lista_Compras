#ifndef ITEM_H
#define ITEM_H

#define ITEM_NOME_MAX 60

typedef struct {
    char nome[ITEM_NOME_MAX];
    int quantidade;
    int comprado;
} Item;

#endif
