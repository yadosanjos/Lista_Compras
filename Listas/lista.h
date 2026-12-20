#ifndef LISTA_H
#define LISTA_H

#include <stddef.h>
#include "../item.h"

typedef Item T;
typedef struct lista Lista;
typedef struct iterador Iterador;

Lista *lista_criar(void);
void lista_destruir(Lista *l);
void lista_limpar(Lista *l);
int lista_vazia(const Lista *l);
size_t lista_tamanho(const Lista *l);
int lista_primeiro(const Lista *l, T *valor);
int lista_ultimo(const Lista *l, T *valor);

int lista_inserir_inicio(Lista *l, T valor);
int lista_inserir_final(Lista *l, T valor);
int lista_remover_inicio(Lista *l, T *valor);
int lista_remover_final(Lista *l, T *valor);
void lista_percorrer(const Lista *l, void (*visitar)(T));

Iterador *lista_inicio(Lista *l);
Iterador *lista_final(Lista *l);
int lista_inserir_antes(Lista *l, Iterador *it, T valor);
int lista_inserir_depois(Lista *l, Iterador *it, T valor);
int lista_remover(Lista *l, Iterador *it, T *valor);

Iterador *iterador_clonar(const Iterador *it);
void iterador_destruir(Iterador *it);
int iterador_valido(const Iterador *it);
int iterador_avancar(Iterador *it);
int iterador_voltar(Iterador *it);
int iterador_obter(const Iterador *it, T *valor);
int iterador_alterar(Iterador *it, T valor);
int iterador_igual(const Iterador *a, const Iterador *b);

#endif
