#include <stdlib.h>
#include "falha_alocacao.h"

#undef malloc
#undef realloc

static long chamadas = 0;
static long falhar_na_chamada = -1;

void falha_reiniciar(long numero)
{
    chamadas = 0;
    falhar_na_chamada = numero;
}

long falha_total_de_chamadas(void)
{
    return chamadas;
}

static int deve_falhar(void)
{
    chamadas++;
    return chamadas == falhar_na_chamada;
}

void *malloc_com_falha(size_t tamanho)
{
    return deve_falhar() ? NULL : malloc(tamanho);
}

void *realloc_com_falha(void *ponteiro, size_t tamanho)
{
    return deve_falhar() ? NULL : realloc(ponteiro, tamanho);
}
