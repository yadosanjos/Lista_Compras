#include <stdint.h>
#include <stdlib.h>
#include "pilha.h"

#define CAPACIDADE_INICIAL 4

struct pilha {
    E *dados;
    size_t tamanho;
    size_t capacidade;
};

static int crescer(Pilha *p)
{
    if (p->capacidade > SIZE_MAX / 2 / sizeof *p->dados)
        return 0;
    size_t nova_capacidade = p->capacidade * 2;
    E *novos_dados = realloc(p->dados, nova_capacidade * sizeof *novos_dados);
    if (novos_dados == NULL)
        return 0;
    p->dados = novos_dados;
    p->capacidade = nova_capacidade;
    return 1;
}

Pilha *pilha_criar(void)
{
    Pilha *p = malloc(sizeof *p);
    if (p == NULL)
        return NULL;
    p->dados = malloc(CAPACIDADE_INICIAL * sizeof *p->dados);
    if (p->dados == NULL) {
        free(p);
        return NULL;
    }
    p->tamanho = 0;
    p->capacidade = CAPACIDADE_INICIAL;
    return p;
}

void pilha_destruir(Pilha *p)
{
    if (p == NULL)
        return;
    free(p->dados);
    free(p);
}

void pilha_limpar(Pilha *p)
{
    if (p != NULL)
        p->tamanho = 0;
}

int pilha_vazia(const Pilha *p)
{
    return p == NULL || p->tamanho == 0;
}

size_t pilha_tamanho(const Pilha *p)
{
    return p == NULL ? 0 : p->tamanho;
}

size_t pilha_capacidade(const Pilha *p)
{
    return p == NULL ? 0 : p->capacidade;
}

int pilha_empilhar(Pilha *p, E valor)
{
    if (p == NULL)
        return 0;
    if (p->tamanho == p->capacidade && !crescer(p))
        return 0;
    p->dados[p->tamanho++] = valor;
    return 1;
}

int pilha_desempilhar(Pilha *p, E *valor)
{
    if (pilha_vazia(p))
        return 0;
    p->tamanho--;
    if (valor != NULL)
        *valor = p->dados[p->tamanho];
    return 1;
}

int pilha_topo(const Pilha *p, E *valor)
{
    if (pilha_vazia(p) || valor == NULL)
        return 0;
    *valor = p->dados[p->tamanho - 1];
    return 1;
}
