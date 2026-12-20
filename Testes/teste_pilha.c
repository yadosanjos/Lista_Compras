#include <stdio.h>
#include <string.h>
#include "../Pilhas/pilha.h"

static int verificacoes;
static int falhas;

#define VERIFICAR(condicao)                                                \
    do {                                                                   \
        verificacoes++;                                                    \
        if (!(condicao)) {                                                 \
            falhas++;                                                      \
            printf("    FALHOU: %s (linha %d)\n", #condicao, __LINE__);    \
        }                                                                  \
    } while (0)

static void executar(const char *nome, void (*teste)(void))
{
    int falhas_antes = falhas;
    teste();
    printf("%s %s\n", falhas == falhas_antes ? "[ OK ]" : "[FALHA]", nome);
}

#define EXECUTAR(teste) executar(#teste, teste)

static Acao nova_acao(TipoAcao tipo, const char *nome, int quantidade, size_t posicao)
{
    Acao acao;
    memset(&acao, 0, sizeof acao);
    acao.tipo = tipo;
    strncpy(acao.item.nome, nome, ITEM_NOME_MAX - 1);
    acao.item.quantidade = quantidade;
    acao.posicao = posicao;
    return acao;
}

static void pilha_nova_esta_vazia(void)
{
    Pilha *p = pilha_criar();
    VERIFICAR(p != NULL);
    VERIFICAR(pilha_vazia(p));
    VERIFICAR(pilha_tamanho(p) == 0);
    VERIFICAR(pilha_capacidade(p) > 0);
    pilha_destruir(p);
}

static void funcoes_rejeitam_pilha_nula(void)
{
    Acao a = nova_acao(ACAO_ADICIONAR, "a", 1, 0);
    VERIFICAR(pilha_vazia(NULL));
    VERIFICAR(pilha_tamanho(NULL) == 0);
    VERIFICAR(pilha_capacidade(NULL) == 0);
    VERIFICAR(!pilha_empilhar(NULL, a));
    VERIFICAR(!pilha_desempilhar(NULL, &a));
    VERIFICAR(!pilha_topo(NULL, &a));
    pilha_limpar(NULL);
    pilha_destruir(NULL);
}

static void desempilha_na_ordem_inversa(void)
{
    Pilha *p = pilha_criar();
    Acao a;
    VERIFICAR(pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "a", 1, 0)));
    VERIFICAR(pilha_empilhar(p, nova_acao(ACAO_REMOVER, "b", 2, 1)));
    VERIFICAR(pilha_empilhar(p, nova_acao(ACAO_MARCAR, "c", 3, 2)));
    VERIFICAR(pilha_tamanho(p) == 3);
    VERIFICAR(!pilha_vazia(p));

    VERIFICAR(pilha_desempilhar(p, &a));
    VERIFICAR(a.tipo == ACAO_MARCAR && strcmp(a.item.nome, "c") == 0 && a.posicao == 2);
    VERIFICAR(pilha_desempilhar(p, &a));
    VERIFICAR(a.tipo == ACAO_REMOVER && strcmp(a.item.nome, "b") == 0 && a.posicao == 1);
    VERIFICAR(pilha_desempilhar(p, &a));
    VERIFICAR(a.tipo == ACAO_ADICIONAR && strcmp(a.item.nome, "a") == 0 && a.posicao == 0);
    VERIFICAR(pilha_vazia(p));
    VERIFICAR(pilha_tamanho(p) == 0);
    pilha_destruir(p);
}

static void topo_consulta_sem_remover(void)
{
    Pilha *p = pilha_criar();
    Acao a;
    pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "a", 1, 0));
    pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "b", 1, 1));
    VERIFICAR(pilha_topo(p, &a) && strcmp(a.item.nome, "b") == 0);
    VERIFICAR(pilha_topo(p, &a) && strcmp(a.item.nome, "b") == 0);
    VERIFICAR(pilha_tamanho(p) == 2);
    VERIFICAR(!pilha_topo(p, NULL));
    pilha_destruir(p);
}

static void desempilhar_de_pilha_vazia_falha(void)
{
    Pilha *p = pilha_criar();
    Acao a;
    VERIFICAR(!pilha_desempilhar(p, &a));
    VERIFICAR(!pilha_desempilhar(p, NULL));
    VERIFICAR(!pilha_topo(p, &a));
    VERIFICAR(pilha_vazia(p));
    VERIFICAR(pilha_tamanho(p) == 0);
    pilha_destruir(p);
}

static void desempilhar_com_destino_nulo_descarta(void)
{
    Pilha *p = pilha_criar();
    pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "a", 1, 0));
    VERIFICAR(pilha_desempilhar(p, NULL));
    VERIFICAR(pilha_vazia(p));
    pilha_destruir(p);
}

static void preserva_todos_os_campos_da_acao(void)
{
    Pilha *p = pilha_criar();
    Acao entrada = nova_acao(ACAO_MARCAR, "leite", 3, 7);
    Acao saida;
    entrada.item.comprado = 1;
    VERIFICAR(pilha_empilhar(p, entrada));
    VERIFICAR(pilha_desempilhar(p, &saida));
    VERIFICAR(saida.tipo == ACAO_MARCAR);
    VERIFICAR(strcmp(saida.item.nome, "leite") == 0);
    VERIFICAR(saida.item.quantidade == 3);
    VERIFICAR(saida.item.comprado == 1);
    VERIFICAR(saida.posicao == 7);
    pilha_destruir(p);
}

static void capacidade_dobra_ao_encher(void)
{
    Pilha *p = pilha_criar();
    size_t inicial = pilha_capacidade(p);
    for (size_t i = 0; i < inicial; i++)
        VERIFICAR(pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "a", 1, i)));
    VERIFICAR(pilha_tamanho(p) == inicial);
    VERIFICAR(pilha_capacidade(p) == inicial);
    VERIFICAR(pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "a", 1, inicial)));
    VERIFICAR(pilha_capacidade(p) == 2 * inicial);
    VERIFICAR(pilha_tamanho(p) == inicial + 1);
    pilha_destruir(p);
}

static void crescimento_preserva_os_valores(void)
{
    enum { N = 500 };
    Pilha *p = pilha_criar();
    Acao a;
    int ok = 1;
    for (int i = 0; i < N; i++)
        ok = ok && pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "item", i, (size_t)i));
    VERIFICAR(ok);
    VERIFICAR(pilha_tamanho(p) == N);
    VERIFICAR(pilha_capacidade(p) >= N);

    ok = 1;
    for (int i = N - 1; i >= 0; i--)
        ok = ok && pilha_desempilhar(p, &a) && a.item.quantidade == i && a.posicao == (size_t)i;
    VERIFICAR(ok);
    VERIFICAR(pilha_vazia(p));
    pilha_destruir(p);
}

static void limpar_zera_o_tamanho_e_mantem_a_capacidade(void)
{
    Pilha *p = pilha_criar();
    for (int i = 0; i < 10; i++)
        pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "a", 1, (size_t)i));
    size_t capacidade = pilha_capacidade(p);
    pilha_limpar(p);
    VERIFICAR(pilha_vazia(p));
    VERIFICAR(pilha_tamanho(p) == 0);
    VERIFICAR(pilha_capacidade(p) == capacidade);
    VERIFICAR(pilha_empilhar(p, nova_acao(ACAO_ADICIONAR, "b", 1, 0)));
    VERIFICAR(pilha_tamanho(p) == 1);
    pilha_destruir(p);
}

static void pilha_funciona_depois_de_esvaziar(void)
{
    Pilha *p = pilha_criar();
    Acao a;
    int ok = 1;
    for (int rodada = 0; rodada < 5; rodada++) {
        for (int i = 0; i < 20; i++)
            ok = ok && pilha_empilhar(p, nova_acao(ACAO_REMOVER, "a", i, (size_t)i));
        for (int i = 19; i >= 0; i--)
            ok = ok && pilha_desempilhar(p, &a) && a.item.quantidade == i;
        ok = ok && pilha_vazia(p);
    }
    VERIFICAR(ok);
    pilha_destruir(p);
}

int main(void)
{
    EXECUTAR(pilha_nova_esta_vazia);
    EXECUTAR(funcoes_rejeitam_pilha_nula);
    EXECUTAR(desempilha_na_ordem_inversa);
    EXECUTAR(topo_consulta_sem_remover);
    EXECUTAR(desempilhar_de_pilha_vazia_falha);
    EXECUTAR(desempilhar_com_destino_nulo_descarta);
    EXECUTAR(preserva_todos_os_campos_da_acao);
    EXECUTAR(capacidade_dobra_ao_encher);
    EXECUTAR(crescimento_preserva_os_valores);
    EXECUTAR(limpar_zera_o_tamanho_e_mantem_a_capacidade);
    EXECUTAR(pilha_funciona_depois_de_esvaziar);

    printf("\n%d verificacoes, %d falha(s).\n", verificacoes, falhas);
    return falhas == 0 ? 0 : 1;
}
