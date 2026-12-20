#ifndef ACAO_H
#define ACAO_H

#include <stddef.h>
#include "item.h"

typedef enum {
    ACAO_ADICIONAR,
    ACAO_REMOVER,
    ACAO_MARCAR
} TipoAcao;

typedef struct {
    TipoAcao tipo;
    Item item;
    size_t posicao;
} Acao;

#endif
