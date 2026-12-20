/**
  @file pilha.h
  @brief TAD Pilha (LIFO) com armazenamento sequencial e capacidade que cresce sozinha.
 
  Os elementos ficam em um vetor alocado dinamicamente. Quando o vetor enche, a capacidade
  dobra (realloc), então empilhar custa Θ(1) amortizado. O vetor nunca encolhe.
 
  Convenção de retorno: as funções que podem falhar devolvem 1 em caso de sucesso e 0 em caso de
  erro (pilha nula, pilha vazia, argumento inválido ou falta de memória). Quando uma operação
  falha, a pilha continua intacta e consistente.
 */
 
#ifndef PILHA_H
#define PILHA_H

#include <stddef.h>
#include "../acao.h"

/** Tipo dos elementos guardados na pilha. */
typedef Acao E;

/** Pilha (tipo opaco). */
typedef struct pilha Pilha;

/**
  @brief Cria uma pilha vazia, capacidade inicial de 4 elementos.
  @return a nova pilha, ou NULL se faltar memória. Θ(1).
 */
Pilha *pilha_criar(void);

/** @brief Libera o vetor e a pilha. Aceita NULL. Θ(1). */
void pilha_destruir(Pilha *p);

/**
  @brief Remove todos os elementos de uma vez. Aceita NULL.
  @note A capacidade é mantida, para a pilha poder ser reutilizada sem nova alocação. Θ(1).
 */
void pilha_limpar(Pilha *p);

/** @brief Diferente de zero se a pilha estiver vazia ou for NULL. Θ(1). */
int pilha_vazia(const Pilha *p);

/** @brief Quantidade de elementos, 0 para NULL. Θ(1). */
size_t pilha_tamanho(const Pilha *p);

/** @brief Capacidade atual do vetor, em elementos, 0 para NULL. Θ(1). */
size_t pilha_capacidade(const Pilha *p);

/**
  @brief Coloca uma cópia de @p valor no topo.

  Se o vetor estiver cheio, a capacidade dobra antes da inserção.

  @return 1 em caso de sucesso; 0 se @p p for NULL ou faltar memória para crescer. Θ(1) amortizado, e Θ(n) no pior caso, quando há realocação.
 */
int pilha_empilhar(Pilha *p, E valor);

/**
  @brief Remove o elemento do topo.
  @param p a pilha.
  @param valor se não for NULL, recebe o elemento removido.
  @return 1 em caso de sucesso; 0 se a pilha for NULL ou estiver vazia. Θ(1).
 */
int pilha_desempilhar(Pilha *p, E *valor);

/**
  @brief Consulta o topo sem removê-lo.
  @param p a pilha.
  @param valor recebe o elemento do topo; não pode ser NULL.
  @return 1 em caso de sucesso; 0 se a pilha for NULL ou estiver vazia, ou se @p valor for NULL. Θ(1).
 */
int pilha_topo(const Pilha *p, E *valor);

#endif
