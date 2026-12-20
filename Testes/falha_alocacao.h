/**
  @file falha_alocacao.h
  @brief Simula falhas de alocação de memória para testar o tratamento de erros.
 
  Quando um arquivo é compilado com `-include Testes/falha_alocacao.h`, todas as chamadas
  a malloc e realloc dele passam por versões que podem falhar de propósito. Assim é possível
  pedir "faça a k-ésima alocação falhar" e conferir se o código se comporta bem.
 */
 
#ifndef FALHA_ALOCACAO_H
#define FALHA_ALOCACAO_H

#include <stdlib.h>

/** Zera o contador de alocações e programa a alocação de número `numero` para falhar, -1 = nenhuma falha). */
void falha_reiniciar(long numero);

/** Devolve quantas alocações foram pedidas desde o último falha_reiniciar(). */
long falha_total_de_chamadas(void);

/** Versão de malloc que devolve NULL quando é a alocação programada para falhar. */
void *malloc_com_falha(size_t tamanho);

/** Versão de realloc que devolve NULL quando é a alocação programada para falhar. */
void *realloc_com_falha(void *ponteiro, size_t tamanho);

#define malloc(tamanho) malloc_com_falha(tamanho)
#define realloc(ponteiro, tamanho) realloc_com_falha(ponteiro, tamanho)

#endif
