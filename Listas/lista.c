#include <stdlib.h>
#include "lista.h"

typedef struct no {
    T valor;
    struct no *ant;
    struct no *prox;
} No;

struct lista {
    No *sentinela;
    size_t tamanho;
};

struct iterador {
    Lista *lista;
    No *atual;
};

static No *inserir_apos(Lista *l, No *pos, T valor)
{
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return NULL;
    novo->valor = valor;
    novo->ant = pos;
    novo->prox = pos->prox;
    pos->prox->ant = novo;
    pos->prox = novo;
    l->tamanho++;
    return novo;
}

static void desligar_e_liberar(Lista *l, No *no, T *valor)
{
    if (valor != NULL)
        *valor = no->valor;
    no->ant->prox = no->prox;
    no->prox->ant = no->ant;
    free(no);
    l->tamanho--;
}

static int iterador_da_lista(const Lista *l, const Iterador *it)
{
    return l != NULL && it != NULL && it->lista == l && iterador_valido(it);
}

Lista *lista_criar(void)
{
    Lista *l = malloc(sizeof *l);
    if (l == NULL)
        return NULL;
    l->sentinela = malloc(sizeof *l->sentinela);
    if (l->sentinela == NULL) {
        free(l);
        return NULL;
    }
    l->sentinela->ant = l->sentinela;
    l->sentinela->prox = l->sentinela;
    l->tamanho = 0;
    return l;
}

void lista_limpar(Lista *l)
{
    if (l == NULL)
        return;
    No *p = l->sentinela->prox;
    while (p != l->sentinela) {
        No *prox = p->prox;
        free(p);
        p = prox;
    }
    l->sentinela->ant = l->sentinela;
    l->sentinela->prox = l->sentinela;
    l->tamanho = 0;
}

void lista_destruir(Lista *l)
{
    if (l == NULL)
        return;
    lista_limpar(l);
    free(l->sentinela);
    free(l);
}

int lista_vazia(const Lista *l)
{
    return l == NULL || l->tamanho == 0;
}

size_t lista_tamanho(const Lista *l)
{
    return l == NULL ? 0 : l->tamanho;
}

int lista_primeiro(const Lista *l, T *valor)
{
    if (lista_vazia(l) || valor == NULL)
        return 0;
    *valor = l->sentinela->prox->valor;
    return 1;
}

int lista_ultimo(const Lista *l, T *valor)
{
    if (lista_vazia(l) || valor == NULL)
        return 0;
    *valor = l->sentinela->ant->valor;
    return 1;
}

int lista_inserir_inicio(Lista *l, T valor)
{
    if (l == NULL)
        return 0;
    return inserir_apos(l, l->sentinela, valor) != NULL;
}

int lista_inserir_final(Lista *l, T valor)
{
    if (l == NULL)
        return 0;
    return inserir_apos(l, l->sentinela->ant, valor) != NULL;
}

int lista_remover_inicio(Lista *l, T *valor)
{
    if (lista_vazia(l))
        return 0;
    desligar_e_liberar(l, l->sentinela->prox, valor);
    return 1;
}

int lista_remover_final(Lista *l, T *valor)
{
    if (lista_vazia(l))
        return 0;
    desligar_e_liberar(l, l->sentinela->ant, valor);
    return 1;
}

void lista_percorrer(const Lista *l, void (*visitar)(T))
{
    if (l == NULL || visitar == NULL)
        return;
    for (No *p = l->sentinela->prox; p != l->sentinela; p = p->prox)
        visitar(p->valor);
}

Iterador *lista_inicio(Lista *l)
{
    if (l == NULL)
        return NULL;
    Iterador *it = malloc(sizeof *it);
    if (it == NULL)
        return NULL;
    it->lista = l;
    it->atual = l->sentinela->prox;
    return it;
}

Iterador *lista_final(Lista *l)
{
    if (l == NULL)
        return NULL;
    Iterador *it = malloc(sizeof *it);
    if (it == NULL)
        return NULL;
    it->lista = l;
    it->atual = l->sentinela->ant;
    return it;
}

int lista_inserir_antes(Lista *l, Iterador *it, T valor)
{
    if (!iterador_da_lista(l, it))
        return 0;
    return inserir_apos(l, it->atual->ant, valor) != NULL;
}

int lista_inserir_depois(Lista *l, Iterador *it, T valor)
{
    if (!iterador_da_lista(l, it))
        return 0;
    return inserir_apos(l, it->atual, valor) != NULL;
}

int lista_remover(Lista *l, Iterador *it, T *valor)
{
    if (!iterador_da_lista(l, it))
        return 0;
    No *removido = it->atual;
    it->atual = removido->prox;
    desligar_e_liberar(l, removido, valor);
    return 1;
}

Iterador *iterador_clonar(const Iterador *it)
{
    if (it == NULL)
        return NULL;
    Iterador *copia = malloc(sizeof *copia);
    if (copia == NULL)
        return NULL;
    *copia = *it;
    return copia;
}

void iterador_destruir(Iterador *it)
{
    free(it);
}

int iterador_valido(const Iterador *it)
{
    return it != NULL && it->atual != it->lista->sentinela;
}

int iterador_avancar(Iterador *it)
{
    if (!iterador_valido(it))
        return 0;
    it->atual = it->atual->prox;
    return iterador_valido(it);
}

int iterador_voltar(Iterador *it)
{
    if (!iterador_valido(it))
        return 0;
    it->atual = it->atual->ant;
    return iterador_valido(it);
}

int iterador_obter(const Iterador *it, T *valor)
{
    if (!iterador_valido(it) || valor == NULL)
        return 0;
    *valor = it->atual->valor;
    return 1;
}

int iterador_alterar(Iterador *it, T valor)
{
    if (!iterador_valido(it))
        return 0;
    it->atual->valor = valor;
    return 1;
}

int iterador_igual(const Iterador *a, const Iterador *b)
{
    return a != NULL && b != NULL && a->lista == b->lista && a->atual == b->atual;
}
