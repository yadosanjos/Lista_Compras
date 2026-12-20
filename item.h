/**
  @file item.h
  @brief Item da lista de compras.
 */
 
#ifndef ITEM_H
#define ITEM_H

/** Tamanho máximo do nome, contando o '\0'. */
#define ITEM_NOME_MAX 60

/** Um item da lista de compras. */
typedef struct {
    char nome[ITEM_NOME_MAX]; /**< Nome, texto terminado em '\0'. */
    int quantidade;           /**< Quantidade desejada, 1 a 9999 na aplicação. */
    int comprado;             /**< Diferente de zero se já foi comprado. */
} Item;

#endif
