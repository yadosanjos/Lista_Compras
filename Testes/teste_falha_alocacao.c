/**
  @file teste_falha_alocacao.c
  @brief Testa o que acontece quando uma alocação de memória falha.
 
  Para cada alocação feita por um cenário de uso da lista e da pilha, o teste
  repete o cenário fazendo justamente aquela alocação falhar. Em todos os casos o código deve
  não travar, devolver 0 nas operações que falharam, manter a estrutura consistente, onde o tamanho só
  aumenta quando a inserção deu certo, e conseguir destruir tudo no final.
 
  Compilação (precisa do -include para trocar malloc e realloc):
    gcc -std=c11 -Wall -Wextra -include Testes/falha_alocacao.h Testes/teste_falha_alocacao.c
        Testes/falha_alocacao.c Listas/lista.c Pilhas/pilha.c -o teste_falha_alocacao
 */

#include <stdio.h>
#include <string.h>
#include "../Listas/lista.h"
#include "../Pilhas/pilha.h"
#include "falha_alocacao.h"

static int erros;
static int contagem;

#define CONFERIR(condicao)                                                          \
    do {                                                                            \
        if (!(condicao)) {                                                          \
            erros++;                                                                \
            printf("  ERRO (falha na alocacao %ld): %s (linha %d)\n", k, #condicao, \
                   __LINE__);                                                       \
        }                                                                           \
    } while (0)

static Item novo_item(const char *nome, int quantidade)
{
    Item item;
    memset(&item, 0, sizeof item);
    strncpy(item.nome, nome, ITEM_NOME_MAX - 1);
    item.quantidade = quantidade;
    return item;
}

static void contar(Item item)
{
    (void)item;
    contagem++;
}

static void cenario_lista(long k)
{
    falha_reiniciar(k);
    Lista *l = lista_criar();
    if (l == NULL) {
        CONFERIR(lista_tamanho(l) == 0);
        return;
    }

    size_t esperado = 0;
    for (int i = 0; i < 6; i++) {
        int ok = (i % 2) ? lista_inserir_inicio(l, novo_item("a", i))
                         : lista_inserir_final(l, novo_item("b", i));
        if (ok)
            esperado++;
        CONFERIR(lista_tamanho(l) == esperado);
    }

    Iterador *it = lista_inicio(l);
    if (it != NULL) {
        iterador_avancar(it);
        if (lista_inserir_antes(l, it, novo_item("c", 1)))
            esperado++;
        CONFERIR(lista_tamanho(l) == esperado);
        if (lista_inserir_depois(l, it, novo_item("d", 2)))
            esperado++;
        CONFERIR(lista_tamanho(l) == esperado);
        if (iterador_valido(it) && lista_remover(l, it, NULL))
            esperado--;
        CONFERIR(lista_tamanho(l) == esperado);
        iterador_destruir(it);
    }

    contagem = 0;
    lista_percorrer(l, contar);
    CONFERIR((size_t)contagem == lista_tamanho(l));

    while (lista_remover_inicio(l, NULL))
        esperado--;
    CONFERIR(esperado == 0 && lista_vazia(l));
    lista_destruir(l);
}

static void cenario_pilha(long k)
{
    falha_reiniciar(k);
    Pilha *p = pilha_criar();
    if (p == NULL) {
        CONFERIR(pilha_tamanho(p) == 0);
        return;
    }

    size_t esperado = 0;
    for (int i = 0; i < 40; i++) {
        Acao acao;
        memset(&acao, 0, sizeof acao);
        acao.posicao = (size_t)i;
        if (pilha_empilhar(p, acao))
            esperado++;
        CONFERIR(pilha_tamanho(p) == esperado);
    }

    Acao topo;
    int ordem_certa = 1;
    int primeiro = 1;
    size_t anterior = 0;
    while (pilha_topo(p, &topo)) {
        if (!primeiro && topo.posicao >= anterior)
            ordem_certa = 0;
        primeiro = 0;
        anterior = topo.posicao;
        pilha_desempilhar(p, NULL);
    }
    CONFERIR(ordem_certa);
    pilha_destruir(p);
}

int main(void)
{
    long k = -1;

    cenario_lista(-1);
    long alocacoes_da_lista = falha_total_de_chamadas();
    cenario_pilha(-1);
    long alocacoes_da_pilha = falha_total_de_chamadas();

    printf("Alocacoes no cenario da lista: %ld | no cenario da pilha: %ld\n", alocacoes_da_lista,
           alocacoes_da_pilha);

    for (k = 1; k <= alocacoes_da_lista; k++)
        cenario_lista(k);
    for (k = 1; k <= alocacoes_da_pilha; k++)
        cenario_pilha(k);

    if (erros == 0)
        printf("Todas as falhas de alocacao foram tratadas (0 erros).\n");
    else
        printf("Foram encontrados %d erro(s).\n", erros);
    return erros == 0 ? 0 : 1;
}
