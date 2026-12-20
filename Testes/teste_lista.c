#include <stdio.h>
#include <string.h>
#include "../Listas/lista.h"

static int verificacoes;
static int falhas;

#define VERIFICAR(condicao)                                                
    do {                                                                   
        verificacoes++;                                                    
        if (!(condicao)) {                                                 
            falhas++;                                                      
            printf("    FALHOU: %s (linha %d)\n", #condicao, __LINE__);    
        }                                                                  
    } while (0)

static void executar(const char *nome, void (*teste)(void))
{
    int falhas_antes = falhas;
    teste();
    printf("%s %s\n", falhas == falhas_antes ? "[ OK ]" : "[FALHA]", nome);
}

#define EXECUTAR(teste) executar(#teste, teste)

static char texto[1024];

static Item novo_item(const char *nome, int quantidade)
{
    Item item;
    memset(&item, 0, sizeof item);
    strncpy(item.nome, nome, ITEM_NOME_MAX - 1);
    item.quantidade = quantidade;
    return item;
}

static void juntar_nome(Item item)
{
    strcat(texto, item.nome);
    strcat(texto, ",");
}

static const char *nomes(const Lista *lista)
{
    texto[0] = '\0';
    lista_percorrer(lista, juntar_nome);
    return texto;
}

static void preencher(Lista *lista, const char *letras)
{
    for (const char *c = letras; *c != '\0'; c++) {
        char nome[2] = {*c, '\0'};
        lista_inserir_final(lista, novo_item(nome, 1));
    }
}

static Iterador *iterador_em(Lista *lista, size_t posicao)
{
    Iterador *it = lista_inicio(lista);
    for (size_t i = 0; i < posicao; i++)
        iterador_avancar(it);
    return it;
}

static Iterador *iterador_no_ultimo(Lista *lista)
{
    return iterador_em(lista, lista_tamanho(lista) - 1);
}

static int esta_em(const Iterador *it, const char *nome)
{
    Item item;
    return iterador_obter(it, &item) && strcmp(item.nome, nome) == 0;
}

static void lista_nova_esta_vazia(void)
{
    Lista *l = lista_criar();
    VERIFICAR(l != NULL);
    VERIFICAR(lista_vazia(l));
    VERIFICAR(lista_tamanho(l) == 0);
    lista_destruir(l);
}

static void funcoes_rejeitam_lista_nula(void)
{
    Item item = novo_item("a", 1);
    Item saida;
    VERIFICAR(lista_vazia(NULL));
    VERIFICAR(lista_tamanho(NULL) == 0);
    VERIFICAR(!lista_inserir_inicio(NULL, item));
    VERIFICAR(!lista_inserir_final(NULL, item));
    VERIFICAR(!lista_remover_inicio(NULL, &saida));
    VERIFICAR(!lista_remover_final(NULL, &saida));
    VERIFICAR(lista_inicio(NULL) == NULL);
    VERIFICAR(!lista_inserir_antes(NULL, NULL, item));
    VERIFICAR(!lista_inserir_depois(NULL, NULL, item));
    VERIFICAR(!lista_remover(NULL, NULL, &saida));
    VERIFICAR(!iterador_valido(NULL));
    VERIFICAR(!iterador_avancar(NULL));
    VERIFICAR(!iterador_obter(NULL, &saida));
    VERIFICAR(!iterador_alterar(NULL, item));
    lista_percorrer(NULL, juntar_nome);
    lista_destruir(NULL);
    iterador_destruir(NULL);
}

static void inserir_no_final_mantem_a_ordem(void)
{
    Lista *l = lista_criar();
    VERIFICAR(lista_inserir_final(l, novo_item("a", 1)));
    VERIFICAR(lista_inserir_final(l, novo_item("b", 1)));
    VERIFICAR(lista_inserir_final(l, novo_item("c", 1)));
    VERIFICAR(lista_tamanho(l) == 3);
    VERIFICAR(!lista_vazia(l));
    VERIFICAR(strcmp(nomes(l), "a,b,c,") == 0);
    lista_destruir(l);
}

static void inserir_no_inicio_inverte_a_ordem(void)
{
    Lista *l = lista_criar();
    VERIFICAR(lista_inserir_inicio(l, novo_item("a", 1)));
    VERIFICAR(lista_inserir_inicio(l, novo_item("b", 1)));
    VERIFICAR(lista_inserir_inicio(l, novo_item("c", 1)));
    VERIFICAR(lista_tamanho(l) == 3);
    VERIFICAR(strcmp(nomes(l), "c,b,a,") == 0);
    lista_destruir(l);
}

static void inserir_nas_duas_pontas(void)
{
    Lista *l = lista_criar();
    VERIFICAR(lista_inserir_final(l, novo_item("b", 1)));
    VERIFICAR(lista_inserir_inicio(l, novo_item("a", 1)));
    VERIFICAR(lista_inserir_final(l, novo_item("c", 1)));
    VERIFICAR(strcmp(nomes(l), "a,b,c,") == 0);
    lista_destruir(l);
}

static void lista_guarda_copia_do_item(void)
{
    Lista *l = lista_criar();
    Item original = novo_item("a", 1);
    Item lido;
    VERIFICAR(lista_inserir_final(l, original));
    original.quantidade = 99;
    strcpy(original.nome, "alterado");
    Iterador *it = lista_inicio(l);
    VERIFICAR(iterador_obter(it, &lido));
    VERIFICAR(strcmp(lido.nome, "a") == 0);
    VERIFICAR(lido.quantidade == 1);
    iterador_destruir(it);
    lista_destruir(l);
}

static void remover_das_pontas_devolve_o_item(void)
{
    Lista *l = lista_criar();
    Item x;
    lista_inserir_final(l, novo_item("a", 5));
    lista_inserir_final(l, novo_item("b", 1));
    lista_inserir_final(l, novo_item("c", 7));
    VERIFICAR(lista_remover_inicio(l, &x));
    VERIFICAR(strcmp(x.nome, "a") == 0 && x.quantidade == 5);
    VERIFICAR(lista_remover_final(l, &x));
    VERIFICAR(strcmp(x.nome, "c") == 0 && x.quantidade == 7);
    VERIFICAR(lista_tamanho(l) == 1);
    VERIFICAR(strcmp(nomes(l), "b,") == 0);
    VERIFICAR(lista_remover_inicio(l, NULL));
    VERIFICAR(lista_vazia(l));
    lista_destruir(l);
}

static void remover_de_lista_vazia_falha(void)
{
    Lista *l = lista_criar();
    Item x;
    VERIFICAR(!lista_remover_inicio(l, &x));
    VERIFICAR(!lista_remover_final(l, &x));
    VERIFICAR(!lista_remover_inicio(l, NULL));
    VERIFICAR(!lista_remover_final(l, NULL));
    VERIFICAR(lista_vazia(l));
    VERIFICAR(lista_tamanho(l) == 0);
    lista_destruir(l);
}

static void lista_funciona_depois_de_esvaziar(void)
{
    Lista *l = lista_criar();
    preencher(l, "ab");
    VERIFICAR(lista_remover_final(l, NULL));
    VERIFICAR(lista_remover_final(l, NULL));
    VERIFICAR(lista_vazia(l));
    VERIFICAR(lista_inserir_inicio(l, novo_item("x", 1)));
    VERIFICAR(lista_inserir_final(l, novo_item("y", 1)));
    VERIFICAR(strcmp(nomes(l), "x,y,") == 0);
    VERIFICAR(lista_tamanho(l) == 2);
    lista_destruir(l);
}

static void destruir_lista_com_elementos(void)
{
    Lista *l = lista_criar();
    preencher(l, "abcdefghij");
    VERIFICAR(lista_tamanho(l) == 10);
    lista_destruir(l);
}

static void percorrer_aceita_funcao_nula(void)
{
    Lista *l = lista_criar();
    preencher(l, "abc");
    lista_percorrer(l, NULL);
    VERIFICAR(lista_tamanho(l) == 3);
    lista_destruir(l);
}

static void iterador_em_lista_vazia_e_invalido(void)
{
    Lista *l = lista_criar();
    Item x;
    Iterador *it = lista_inicio(l);
    VERIFICAR(it != NULL);
    VERIFICAR(!iterador_valido(it));
    VERIFICAR(!iterador_avancar(it));
    VERIFICAR(!iterador_obter(it, &x));
    VERIFICAR(!iterador_alterar(it, novo_item("a", 1)));
    VERIFICAR(!lista_inserir_antes(l, it, novo_item("a", 1)));
    VERIFICAR(!lista_inserir_depois(l, it, novo_item("a", 1)));
    VERIFICAR(!lista_remover(l, it, &x));
    VERIFICAR(lista_vazia(l));
    iterador_destruir(it);
    lista_destruir(l);
}

static void iterador_avanca_ate_o_fim(void)
{
    Lista *l = lista_criar();
    preencher(l, "abc");
    Iterador *it = lista_inicio(l);
    VERIFICAR(esta_em(it, "a"));
    VERIFICAR(iterador_avancar(it) && esta_em(it, "b"));
    VERIFICAR(iterador_avancar(it) && esta_em(it, "c"));
    VERIFICAR(!iterador_avancar(it));
    VERIFICAR(!iterador_valido(it));
    VERIFICAR(!iterador_avancar(it));
    iterador_destruir(it);
    lista_destruir(l);
}

static void iterador_obtem_e_altera_o_item(void)
{
    Lista *l = lista_criar();
    Item x;
    preencher(l, "abc");
    Iterador *it = iterador_em(l, 1);
    VERIFICAR(!iterador_obter(it, NULL));
    VERIFICAR(iterador_alterar(it, novo_item("B", 9)));
    VERIFICAR(iterador_obter(it, &x));
    VERIFICAR(strcmp(x.nome, "B") == 0 && x.quantidade == 9);
    VERIFICAR(strcmp(nomes(l), "a,B,c,") == 0);
    VERIFICAR(lista_tamanho(l) == 3);
    iterador_destruir(it);
    lista_destruir(l);
}

static void inserir_antes_e_depois_com_iterador(void)
{
    Lista *l = lista_criar();
    Item x;
    preencher(l, "ac");

    Iterador *it = iterador_em(l, 1);
    VERIFICAR(esta_em(it, "c"));
    VERIFICAR(lista_inserir_antes(l, it, novo_item("b", 1)));
    VERIFICAR(strcmp(nomes(l), "a,b,c,") == 0);
    VERIFICAR(esta_em(it, "c"));
    VERIFICAR(lista_inserir_depois(l, it, novo_item("d", 1)));
    VERIFICAR(strcmp(nomes(l), "a,b,c,d,") == 0);
    VERIFICAR(esta_em(it, "c"));
    iterador_destruir(it);

    it = lista_inicio(l);
    VERIFICAR(lista_inserir_antes(l, it, novo_item("z", 1)));
    VERIFICAR(strcmp(nomes(l), "z,a,b,c,d,") == 0);
    iterador_destruir(it);

    it = iterador_no_ultimo(l);
    VERIFICAR(esta_em(it, "d"));
    VERIFICAR(lista_inserir_depois(l, it, novo_item("e", 1)));
    VERIFICAR(strcmp(nomes(l), "z,a,b,c,d,e,") == 0);
    iterador_destruir(it);
    VERIFICAR(lista_tamanho(l) == 6);

    VERIFICAR(lista_remover_final(l, &x) && strcmp(x.nome, "e") == 0);
    VERIFICAR(lista_remover_inicio(l, &x) && strcmp(x.nome, "z") == 0);
    VERIFICAR(strcmp(nomes(l), "a,b,c,d,") == 0);
    VERIFICAR(lista_tamanho(l) == 4);
    lista_destruir(l);
}

static void remover_com_iterador_avanca_para_o_proximo(void)
{
    Lista *l = lista_criar();
    Item x;
    preencher(l, "abcd");

    Iterador *it = iterador_em(l, 1);
    VERIFICAR(lista_remover(l, it, &x));
    VERIFICAR(strcmp(x.nome, "b") == 0);
    VERIFICAR(esta_em(it, "c"));
    VERIFICAR(strcmp(nomes(l), "a,c,d,") == 0);
    VERIFICAR(lista_tamanho(l) == 3);
    iterador_destruir(it);

    it = lista_inicio(l);
    VERIFICAR(lista_remover(l, it, NULL));
    VERIFICAR(esta_em(it, "c"));
    VERIFICAR(strcmp(nomes(l), "c,d,") == 0);
    iterador_destruir(it);

    it = iterador_no_ultimo(l);
    VERIFICAR(lista_remover(l, it, &x));
    VERIFICAR(strcmp(x.nome, "d") == 0);
    VERIFICAR(!iterador_valido(it));
    VERIFICAR(!lista_remover(l, it, &x));
    VERIFICAR(strcmp(nomes(l), "c,") == 0);
    iterador_destruir(it);

    VERIFICAR(lista_inserir_final(l, novo_item("x", 1)));
    VERIFICAR(strcmp(nomes(l), "c,x,") == 0);
    VERIFICAR(lista_remover_final(l, &x) && strcmp(x.nome, "x") == 0);

    it = lista_inicio(l);
    VERIFICAR(lista_remover(l, it, NULL));
    VERIFICAR(lista_vazia(l));
    VERIFICAR(!iterador_valido(it));
    iterador_destruir(it);

    VERIFICAR(lista_inserir_final(l, novo_item("n", 1)));
    VERIFICAR(strcmp(nomes(l), "n,") == 0);
    lista_destruir(l);
}

static void iterador_de_outra_lista_e_rejeitado(void)
{
    Lista *l1 = lista_criar();
    Lista *l2 = lista_criar();
    Item x;
    preencher(l1, "a");
    preencher(l2, "b");

    Iterador *it = lista_inicio(l1);
    VERIFICAR(!lista_inserir_antes(l2, it, novo_item("x", 1)));
    VERIFICAR(!lista_inserir_depois(l2, it, novo_item("x", 1)));
    VERIFICAR(!lista_remover(l2, it, &x));
    VERIFICAR(strcmp(nomes(l2), "b,") == 0);
    VERIFICAR(strcmp(nomes(l1), "a,") == 0);
    iterador_destruir(it);
    lista_destruir(l1);
    lista_destruir(l2);
}

static void iterador_invalido_e_rejeitado(void)
{
    Lista *l = lista_criar();
    Item x;
    preencher(l, "a");

    Iterador *it = lista_inicio(l);
    VERIFICAR(!iterador_avancar(it));
    VERIFICAR(!iterador_valido(it));
    VERIFICAR(!lista_inserir_antes(l, it, novo_item("x", 1)));
    VERIFICAR(!lista_inserir_depois(l, it, novo_item("x", 1)));
    VERIFICAR(!lista_remover(l, it, &x));
    VERIFICAR(!iterador_obter(it, &x));
    VERIFICAR(!iterador_alterar(it, novo_item("x", 1)));
    VERIFICAR(lista_tamanho(l) == 1);
    VERIFICAR(strcmp(nomes(l), "a,") == 0);
    iterador_destruir(it);
    lista_destruir(l);
}

static void muitos_elementos(void)
{
    enum { N = 1000 };
    Lista *l = lista_criar();
    int ok = 1;
    for (int i = 0; i < N; i++) {
        ok = ok && lista_inserir_final(l, novo_item("m", i));
        ok = ok && lista_inserir_inicio(l, novo_item("i", i));
    }
    VERIFICAR(ok);
    VERIFICAR(lista_tamanho(l) == 2 * N);

    Iterador *it = lista_inicio(l);
    Item x;
    ok = 1;
    for (int i = N - 1; i >= 0; i--) {
        ok = ok && iterador_obter(it, &x) && x.nome[0] == 'i' && x.quantidade == i;
        iterador_avancar(it);
    }
    for (int i = 0; i < N; i++) {
        ok = ok && iterador_obter(it, &x) && x.nome[0] == 'm' && x.quantidade == i;
        iterador_avancar(it);
    }
    VERIFICAR(ok);
    VERIFICAR(!iterador_valido(it));
    iterador_destruir(it);

    ok = 1;
    while (!lista_vazia(l)) {
        ok = ok && lista_remover_inicio(l, NULL);
        if (!lista_vazia(l))
            ok = ok && lista_remover_final(l, NULL);
    }
    VERIFICAR(ok);
    VERIFICAR(lista_tamanho(l) == 0);
    lista_destruir(l);
}

int main(void)
{
    EXECUTAR(lista_nova_esta_vazia);
    EXECUTAR(funcoes_rejeitam_lista_nula);
    EXECUTAR(inserir_no_final_mantem_a_ordem);
    EXECUTAR(inserir_no_inicio_inverte_a_ordem);
    EXECUTAR(inserir_nas_duas_pontas);
    EXECUTAR(lista_guarda_copia_do_item);
    EXECUTAR(remover_das_pontas_devolve_o_item);
    EXECUTAR(remover_de_lista_vazia_falha);
    EXECUTAR(lista_funciona_depois_de_esvaziar);
    EXECUTAR(destruir_lista_com_elementos);
    EXECUTAR(percorrer_aceita_funcao_nula);
    EXECUTAR(iterador_em_lista_vazia_e_invalido);
    EXECUTAR(iterador_avanca_ate_o_fim);
    EXECUTAR(iterador_obtem_e_altera_o_item);
    EXECUTAR(inserir_antes_e_depois_com_iterador);
    EXECUTAR(remover_com_iterador_avanca_para_o_proximo);
    EXECUTAR(iterador_de_outra_lista_e_rejeitado);
    EXECUTAR(iterador_invalido_e_rejeitado);
    EXECUTAR(muitos_elementos);

    printf("\n%d verificacoes, %d falha(s).\n", verificacoes, falhas);
    return falhas == 0 ? 0 : 1;
}
