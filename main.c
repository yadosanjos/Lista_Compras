#include <ctype.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Listas/lista.h"
#include "Pilhas/pilha.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define QUANTIDADE_MAX 9999

static int numero_atual;
static unsigned long total_unidades;

static void descartar_resto_da_linha(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

static int ler_linha(const char *mensagem, char *destino, size_t tamanho)
{
    printf("%s", mensagem);
    if (fgets(destino, (int)tamanho, stdin) == NULL)
        return 0;
    size_t n = strlen(destino);
    if (n > 0 && destino[n - 1] == '\n')
        destino[n - 1] = '\0';
    else
        descartar_resto_da_linha();
    return 1;
}

static int ler_inteiro(const char *mensagem, int *valor)
{
    char linha[32];
    if (!ler_linha(mensagem, linha, sizeof linha))
        return -1;
    char *fim;
    long numero = strtol(linha, &fim, 10);
    if (fim == linha)
        return 0;
    while (isspace((unsigned char)*fim))
        fim++;
    if (*fim != '\0' || numero < INT_MIN || numero > INT_MAX)
        return 0;
    *valor = (int)numero;
    return 1;
}

static void aparar(char *texto)
{
    size_t inicio = 0;
    while (isspace((unsigned char)texto[inicio]))
        inicio++;
    size_t fim = strlen(texto);
    while (fim > inicio && isspace((unsigned char)texto[fim - 1]))
        fim--;
    memmove(texto, texto + inicio, fim - inicio);
    texto[fim - inicio] = '\0';
}

static int ler_nome(const char *mensagem, char *destino)
{
    if (!ler_linha(mensagem, destino, ITEM_NOME_MAX))
        return 0;
    aparar(destino);
    return destino[0] != '\0';
}

static int nomes_iguais(const char *a, const char *b)
{
    while (*a != '\0' && *b != '\0') {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == *b;
}

static int ler_item(Item *item)
{
    int quantidade;
    if (!ler_nome("Nome do item: ", item->nome)) {
        puts("Nome inválido.");
        return 0;
    }
    if (ler_inteiro("Quantidade: ", &quantidade) != 1 || quantidade < 1 || quantidade > QUANTIDADE_MAX) {
        printf("Quantidade inválida (use um número de 1 a %d).\n", QUANTIDADE_MAX);
        return 0;
    }
    item->quantidade = quantidade;
    item->comprado = 0;
    return 1;
}

static void registrar(Pilha *historico, TipoAcao tipo, Item item, size_t posicao)
{
    Acao acao;
    acao.tipo = tipo;
    acao.item = item;
    acao.posicao = posicao;
    if (!pilha_empilhar(historico, acao)) {
        pilha_limpar(historico);
        puts("Aviso: sem memória para o histórico; o desfazer foi reiniciado.");
    }
}

static int buscar(Lista *lista, const char *nome, Iterador **encontrado, size_t *posicao)
{
    Iterador *it = lista_inicio(lista);
    if (it == NULL)
        return -1;
    size_t indice = 0;
    Item item;
    while (iterador_valido(it)) {
        if (iterador_obter(it, &item) && nomes_iguais(item.nome, nome)) {
            *encontrado = it;
            *posicao = indice;
            return 1;
        }
        iterador_avancar(it);
        indice++;
    }
    iterador_destruir(it);
    return 0;
}

static Iterador *localizar(Lista *lista, const char *mensagem, size_t *posicao)
{
    char nome[ITEM_NOME_MAX];
    Iterador *it = NULL;
    if (!ler_nome(mensagem, nome)) {
        puts("Nome inválido.");
        return NULL;
    }
    int resultado = buscar(lista, nome, &it, posicao);
    if (resultado < 0)
        puts("Erro: sem memória.");
    else if (resultado == 0)
        puts("Item não encontrado.");
    return it;
}

static Iterador *ir_para(Lista *lista, size_t posicao)
{
    Iterador *it = lista_inicio(lista);
    if (it == NULL)
        return NULL;
    for (size_t i = 0; i < posicao && iterador_valido(it); i++)
        iterador_avancar(it);
    if (!iterador_valido(it)) {
        iterador_destruir(it);
        return NULL;
    }
    return it;
}

static void adicionar_extremidade(Lista *lista, Pilha *historico, int no_inicio)
{
    Item item;
    if (!ler_item(&item))
        return;
    size_t posicao = no_inicio ? 0 : lista_tamanho(lista);
    int ok = no_inicio ? lista_inserir_inicio(lista, item) : lista_inserir_final(lista, item);
    if (!ok) {
        puts("Erro: sem memória para adicionar.");
        return;
    }
    registrar(historico, ACAO_ADICIONAR, item, posicao);
    printf("\"%s\" adicionado.\n", item.nome);
}

static void adicionar_depois(Lista *lista, Pilha *historico)
{
    size_t posicao;
    Iterador *it = localizar(lista, "Adicionar depois de qual item? ", &posicao);
    if (it == NULL)
        return;
    Item item;
    if (ler_item(&item)) {
        if (lista_inserir_depois(lista, it, item)) {
            registrar(historico, ACAO_ADICIONAR, item, posicao + 1);
            printf("\"%s\" adicionado.\n", item.nome);
        } else {
            puts("Erro: sem memória para adicionar.");
        }
    }
    iterador_destruir(it);
}

static void remover_por_nome(Lista *lista, Pilha *historico)
{
    size_t posicao;
    Iterador *it = localizar(lista, "Nome do item a remover: ", &posicao);
    if (it == NULL)
        return;
    Item removido;
    if (lista_remover(lista, it, &removido)) {
        registrar(historico, ACAO_REMOVER, removido, posicao);
        printf("\"%s\" removido.\n", removido.nome);
    }
    iterador_destruir(it);
}

static void remover_extremidade(Lista *lista, Pilha *historico, int do_inicio)
{
    if (lista_vazia(lista)) {
        puts("A lista está vazia.");
        return;
    }
    size_t posicao = do_inicio ? 0 : lista_tamanho(lista) - 1;
    Item removido;
    int ok = do_inicio ? lista_remover_inicio(lista, &removido) : lista_remover_final(lista, &removido);
    if (ok) {
        registrar(historico, ACAO_REMOVER, removido, posicao);
        printf("\"%s\" removido.\n", removido.nome);
    }
}

static void alternar_comprado(Lista *lista, Pilha *historico)
{
    size_t posicao;
    Iterador *it = localizar(lista, "Nome do item: ", &posicao);
    if (it == NULL)
        return;
    Item item;
    if (iterador_obter(it, &item)) {
        Item antigo = item;
        item.comprado = !item.comprado;
        if (iterador_alterar(it, item)) {
            registrar(historico, ACAO_MARCAR, antigo, posicao);
            printf("\"%s\" marcado como %s.\n", item.nome, item.comprado ? "comprado" : "pendente");
        }
    }
    iterador_destruir(it);
}

static void mostrar_item(Item item)
{
    numero_atual++;
    total_unidades += (unsigned long)item.quantidade;
    printf("%2d. [%c] %s (%d %s)\n", numero_atual, item.comprado ? 'x' : ' ', item.nome,
           item.quantidade, item.quantidade == 1 ? "unidade" : "unidades");
}

static void listar(const Lista *lista)
{
    if (lista_vazia(lista)) {
        puts("A lista está vazia.");
        return;
    }
    numero_atual = 0;
    total_unidades = 0;
    lista_percorrer(lista, mostrar_item);
    printf("Total: %lu %s.\n", total_unidades, total_unidades == 1 ? "item" : "itens");
}

static const char *descricao_da_acao(TipoAcao tipo)
{
    switch (tipo) {
    case ACAO_ADICIONAR:
        return "adição";
    case ACAO_REMOVER:
        return "remoção";
    case ACAO_MARCAR:
        return "marcação";
    }
    return "ação";
}

static void desfazer(Lista *lista, Pilha *historico)
{
    if (pilha_vazia(historico)) {
        puts("Não há nada para desfazer.");
        return;
    }
    Acao acao;
    if (!pilha_desempilhar(historico, &acao))
        return;
    int ok = 0;
    Iterador *it;
    switch (acao.tipo) {
    case ACAO_ADICIONAR:
        it = ir_para(lista, acao.posicao);
        if (it != NULL) {
            ok = lista_remover(lista, it, NULL);
            iterador_destruir(it);
        }
        break;
    case ACAO_REMOVER:
        if (acao.posicao == 0) {
            ok = lista_inserir_inicio(lista, acao.item);
        } else if (acao.posicao >= lista_tamanho(lista)) {
            ok = lista_inserir_final(lista, acao.item);
        } else {
            it = ir_para(lista, acao.posicao);
            if (it != NULL) {
                ok = lista_inserir_antes(lista, it, acao.item);
                iterador_destruir(it);
            }
        }
        break;
    case ACAO_MARCAR:
        it = ir_para(lista, acao.posicao);
        if (it != NULL) {
            ok = iterador_alterar(it, acao.item);
            iterador_destruir(it);
        }
        break;
    }
    if (!ok) {
        pilha_limpar(historico);
        puts("Não foi possível desfazer; o histórico foi reiniciado.");
        return;
    }
    printf("Desfeito: %s de \"%s\".\n", descricao_da_acao(acao.tipo), acao.item.nome);
}

static void mostrar_historico(const Pilha *historico)
{
    printf("Ações no histórico: %lu (capacidade da pilha: %lu).\n",
           (unsigned long)pilha_tamanho(historico), (unsigned long)pilha_capacidade(historico));
    if (pilha_vazia(historico)) {
        puts("Nenhuma ação para desfazer.");
        return;
    }
    Acao topo;
    if (pilha_topo(historico, &topo))
        printf("Próxima ação a desfazer: %s de \"%s\".\n", descricao_da_acao(topo.tipo), topo.item.nome);
}

static void mostrar_menu(void)
{
    puts("\n=== Lista de Compras ===");
    puts(" 1 - Adicionar item no início");
    puts(" 2 - Adicionar item no fim");
    puts(" 3 - Adicionar item depois de outro");
    puts(" 4 - Remover item pelo nome");
    puts(" 5 - Remover o primeiro item");
    puts(" 6 - Remover o último item");
    puts(" 7 - Marcar/desmarcar como comprado");
    puts(" 8 - Listar itens");
    puts(" 9 - Desfazer a última ação");
    puts("10 - Ver o histórico (pilha)");
    puts(" 0 - Sair");
}

int main(void)
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    Lista *lista = lista_criar();
    Pilha *historico = pilha_criar();
    if (lista == NULL || historico == NULL) {
        fprintf(stderr, "Erro: sem memória para iniciar o programa.\n");
        lista_destruir(lista);
        pilha_destruir(historico);
        return 1;
    }

    int opcao = -1;
    while (opcao != 0) {
        mostrar_menu();
        int leitura = ler_inteiro("Escolha uma opção: ", &opcao);
        if (leitura < 0)
            break;
        if (leitura == 0) {
            puts("Opção inválida.");
            opcao = -1;
            continue;
        }
        switch (opcao) {
        case 1:
            adicionar_extremidade(lista, historico, 1);
            break;
        case 2:
            adicionar_extremidade(lista, historico, 0);
            break;
        case 3:
            adicionar_depois(lista, historico);
            break;
        case 4:
            remover_por_nome(lista, historico);
            break;
        case 5:
            remover_extremidade(lista, historico, 1);
            break;
        case 6:
            remover_extremidade(lista, historico, 0);
            break;
        case 7:
            alternar_comprado(lista, historico);
            break;
        case 8:
            listar(lista);
            break;
        case 9:
            desfazer(lista, historico);
            break;
        case 10:
            mostrar_historico(historico);
            break;
        case 0:
            break;
        default:
            puts("Opção inválida.");
        }
    }

    lista_destruir(lista);
    pilha_destruir(historico);
    puts("Até logo!");
    return 0;
}
