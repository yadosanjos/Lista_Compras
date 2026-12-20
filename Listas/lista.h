/**
  @file lista.h
  @brief TAD Lista duplamente encadeada, circular, com nó sentinela.

A lista guarda cópias de valores do tipo T, como Item. Os nós, a sentinela e os
iteradores são detalhes internos de lista.c, quem usa este header só enxerga os tipos opacos
Lista e Iterador.
 
As operações nas extremidades, início e fim, são feitas direto pela lista. 
Posições intermediárias só são acessadas por meio de um Iterador.
 
Convenção de retorno, as funções que podem falhar devolvem 1 em caso de sucesso e 0 em caso de
erro, como argumento nulo ou inválido, lista vazia ou falta de memória. Quando uma operação falha,
a lista continua intacta.
*/

#ifndef LISTA_H
#define LISTA_H

#include <stddef.h>
#include "../item.h"

/** Tipo dos elementos guardados na lista. */
typedef Item T;

/** Lista (tipo opaco). */
typedef struct lista Lista;

/** Iterador (tipo opaco), que representa uma posição de uma lista. */
typedef struct iterador Iterador;


/** @name Criação, destruição e consulta */

/**
  @brief Cria uma lista vazia.
  @return a nova lista, ou NULL se faltar memória. Θ(1).
 */
Lista *lista_criar(void);

/**
  @brief Libera todos os nós e a própria lista. Aceita NULL.
  @warning Todos os iteradores dessa lista se tornam inválidos e não podem mais ser usados, apenas destruídos com iterador_destruir(). Θ(n).
 */
void lista_destruir(Lista *l);

/** @brief Diferente de zero se a lista estiver vazia ou for NULL. Θ(1). */
int lista_vazia(const Lista *l);

/** @brief Quantidade de elementos, 0 para NULL. Θ(1). */
size_t lista_tamanho(const Lista *l);


/** @name Operações nas extremidades */

/**
  @brief Insere uma cópia de @p valor antes do primeiro elemento.
  @return 1 em caso de sucesso; 0 se @p l for NULL ou faltar memória. Θ(1).
 */
int lista_inserir_inicio(Lista *l, T valor);

/**
  @brief Insere uma cópia de @p valor depois do último elemento.
  @return 1 em caso de sucesso; 0 se @p l for NULL ou faltar memória. Θ(1).
 */
int lista_inserir_final(Lista *l, T valor);

/**
  @brief Remove o primeiro elemento.
  @param l a lista.
  @param valor se não for NULL, recebe o elemento removido.
  @return 1 em caso de sucesso; 0 se a lista for NULL ou estiver vazia. Θ(1).
 */
int lista_remover_inicio(Lista *l, T *valor);

/**
  @brief Remove o último elemento.
  @param l a lista.
  @param valor se não for NULL, recebe o elemento removido.
  @return 1 em caso de sucesso; 0 se a lista for NULL ou estiver vazia. Θ(1).
 */
int lista_remover_final(Lista *l, T *valor);

/**
  @brief Chama @p visitar para cada elemento, do primeiro ao último.
 
  Não faz nada se @p l ou @p visitar forem NULL.

  @warning A função @p visitar não pode inserir nem remover elementos da lista. Θ(n).
 */
void lista_percorrer(const Lista *l, void (*visitar)(T));

/** @name Operações em posições intermediárias (via iterador) */

/**
  @brief Cria um iterador posicionado no primeiro elemento.
 
  Em uma lista vazia o iterador já nasce inválido, iterador_valido() devolve 0.

  @return o iterador, ou NULL se @p l for NULL ou faltar memória. Θ(1).
  @note Quem recebe o iterador deve liberá-lo com iterador_destruir().
 */
Iterador *lista_inicio(Lista *l);

/**
  @brief Insere @p valor imediatamente antes do elemento apontado por @p it.
 
  O iterador continua apontando para o mesmo elemento de antes.

  @return 1 em caso de sucesso, 0 se @p it for inválido, não pertencer a @p l ou faltar memória. Θ(1).
 */
int lista_inserir_antes(Lista *l, Iterador *it, T valor);

/**
  @brief Insere @p valor imediatamente depois do elemento apontado por @p it.
 
  O iterador continua apontando para o mesmo elemento de antes.

  @return 1 em caso de sucesso; 0 se @p it for inválido, não pertencer a @p l ou faltar memória. Θ(1).
 */
int lista_inserir_depois(Lista *l, Iterador *it, T valor);

/**
  @brief Remove o elemento apontado por @p it.
 
  Depois da remoção, @p it passa a apontar para o elemento seguinte, e fica inválido se o removido era o último.

  @param l  a lista de onde remover.
  @param it iterador que aponta para o elemento a remover.
  @param valor se não for NULL, recebe o elemento removido.
  @return 1 em caso de sucesso; 0 se @p it for inválido ou não pertencer a @p l. Θ(1).
  @warning Qualquer OUTRO iterador que apontasse para o elemento removido fica inválido e não deve mais ser usado.
 */
int lista_remover(Lista *l, Iterador *it, T *valor);


/** @name Iterador */

/** @brief Libera o iterador, apenas ele, nunca o elemento. Aceita NULL. Θ(1). */
void iterador_destruir(Iterador *it);

/** @brief Diferente de zero se @p it aponta para um elemento, e não para o fim. Θ(1). */
int iterador_valido(const Iterador *it);

/**
  @brief Avança para o próximo elemento.
  @return 1 se o iterador continua válido depois de avançar; 0 se ele já era inválido ou chegou ao fim da lista. Θ(1).
 */
int iterador_avancar(Iterador *it);

/**
  @brief Copia para @p valor o elemento apontado.
  @return 1 em caso de sucesso; 0 se @p it for inválido ou @p valor for NULL. Θ(1).
 */
int iterador_obter(const Iterador *it, T *valor);

/**
  @brief Substitui o elemento apontado por @p valor.
  @return 1 em caso de sucesso; 0 se @p it for inválido. Θ(1).
 */
int iterador_alterar(Iterador *it, T valor);

#endif
