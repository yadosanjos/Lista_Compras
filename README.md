# Lista de Compras
 
Trabalho prático em grupo de **Estruturas de Dados**: uma aplicação de terminal para montar uma
lista de compras, usando duas estruturas de dados lineares implementadas pelo próprio grupo.
 
| Estrutura | Papel na aplicação |
|---|---|
| **Lista** duplamente encadeada, circular, com nó sentinela e iteradores | Guarda os itens da compra, na ordem em que o usuário quer vê-los. Inserções e remoções no meio (adicionar depois de um item, remover pelo nome, marcar como comprado) são feitas por iteradores. |
| **Pilha** em vetor dinâmico (cresce sozinha) | Guarda o histórico de ações. A opção "Desfazer" desempilha a última ação e a reverte. |
 
## Integrantes
 
- Yasmin dos Anjos Pinheiro
 
 
Repositório: https://github.com/yadosanjos/Lista_Compras
 
## Organização das pastas
 
```
Lista_Compras/
├── main.c                      aplicação (menu); usa só a API pública dos TADs
├── item.h  acao.h              tipos de dados guardados (Item e Acao)
├── Listas/lista.h  lista.c     TAD Lista (interface e implementação)
├── Pilhas/pilha.h  pilha.c     TAD Pilha (interface e implementação)
├── Testes/                     testes unitários e teste de falha de alocação
├── docs/DOCUMENTACAO.md        documentação do projeto
├── Doxyfile                    configuração do Doxygen
└── Makefile
```
 
## Como compilar e executar
 
Precisa de `gcc` (C11). Na pasta do projeto:
 
```sh
gcc -std=c11 -Wall -Wextra -pedantic main.c Listas/lista.c Pilhas/pilha.c -o compras
```
 
Para executar: `./compras` (Linux e macOS) ou `.\compras` (Windows, PowerShell).
 
O `Makefile` faz o mesmo, se preferir: `make` compila e `make run` compila e executa. No Windows
com MinGW, use `mingw32-make` no lugar de `make`.
 
## Como usar
 
O programa mostra um menu numerado:
 
```
 1 - Adicionar item no início         6 - Remover o último item
 2 - Adicionar item no fim            7 - Marcar/desmarcar como comprado
 3 - Adicionar item depois de outro   8 - Listar itens
 4 - Remover item pelo nome           9 - Desfazer a última ação
 5 - Remover o primeiro item         10 - Ver o histórico (pilha)
 0 - Sair
```
 
Todas as ações que mudam a lista (adicionar, remover e marcar) entram no histórico, e a opção 9
as desfaz uma a uma, da mais recente para a mais antiga.
 
## Testes
 
```sh
gcc -std=c11 -Wall -Wextra Testes/teste_lista.c Listas/lista.c -o teste_lista
gcc -std=c11 -Wall -Wextra Testes/teste_pilha.c Pilhas/pilha.c -o teste_pilha
gcc -std=c11 -Wall -Wextra -include Testes/falha_alocacao.h Testes/teste_falha_alocacao.c Testes/falha_alocacao.c Listas/lista.c Pilhas/pilha.c -o teste_falha_alocacao
```
 
Depois é só executar cada um (`./teste_lista`, `./teste_pilha` e `./teste_falha_alocacao`; no
Windows, `.\teste_lista` e assim por diante). Com o `Makefile`: `make test` roda os testes
unitários e `make test-falha` roda o teste de falha de alocação.
 
* `Testes/teste_lista.c` e `Testes/teste_pilha.c` cobrem as operações, os casos de lista/pilha
  vazia, ponteiros nulos, iteradores inválidos ou de outra lista e muitos elementos.
* `Testes/teste_falha_alocacao.c` roda um cenário de uso da lista e da pilha repetidas vezes,
  fazendo a 1ª, a 2ª, a 3ª... alocação falhar. O código deve devolver 0 nas operações afetadas,
  manter o tamanho correto e conseguir destruir tudo no final.
 
## Documentação
 
* [Documentação do projeto](docs/DOCUMENTACAO.md): decisões de implementação, API, complexidade e
  gerenciamento de memória.
* Documentação automática da API (Doxygen): instale o [Doxygen](https://www.doxygen.nl/), rode
  `doxygen Doxyfile` (ou `make docs`) e abra `docs/html/index.html`. Os comentários estão nos arquivos `.h`.
 