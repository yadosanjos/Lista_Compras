#ifndef PILHA_H
#define PILHA_H

#include <stddef.h>
#include "../acao.h"

typedef Acao E;
typedef struct pilha Pilha;

Pilha *pilha_criar(void);
void pilha_destruir(Pilha *p);
void pilha_limpar(Pilha *p);
int pilha_vazia(const Pilha *p);
size_t pilha_tamanho(const Pilha *p);
size_t pilha_capacidade(const Pilha *p);
int pilha_empilhar(Pilha *p, E valor);
int pilha_desempilhar(Pilha *p, E *valor);
int pilha_topo(const Pilha *p, E *valor);

#endif
