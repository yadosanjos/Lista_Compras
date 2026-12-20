/**
  @file acao.h
  @brief Ação registrada no histórico, usada para desfazer.
 */

#ifndef ACAO_H
#define ACAO_H

#include <stddef.h>
#include "item.h"

/** Tipo de ação que pode ser desfeita. */
typedef enum {
    ACAO_ADICIONAR, /**< Um item foi adicionado, desfazer = remover. */
    ACAO_REMOVER,   /**< Um item foi removido, desfazer = reinserir. */
    ACAO_MARCAR     /**< O item foi marcado/desmarcado, desfazer = restaurar o estado antigo. */
} TipoAcao;

/** Uma ação do usuário, com o que é preciso para desfazer ela. */
typedef struct {
    TipoAcao tipo;  /**< O que foi feito. */
    Item item;      /**< Item removido, ou estado antigo do item (ver ::TipoAcao). */
    size_t posicao; /**< Posição, a partir de 0, do item na lista. */
} Acao;

#endif
