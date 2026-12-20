# Documentação do projeto: Lista de Compras

Trabalho prático em grupo de Estruturas de Dados Lineares.

## Integrantes

- Yasmin dos Anjos Pinheiro

Repositório: https://github.com/yadosanjos/Lista_Compras



## Compilação e execução

Precisa de `gcc` (C11) e `make` (no Windows com MinGW, use `mingw32-make`). Na pasta do projeto:

```sh
make            # compila a aplicação (gera ./compras)
make run        # compila e executa
make test       # testes unitários da lista e da pilha
make test-falha # teste de falha de alocação
make docs       # documentação automática (Doxygen) em docs/html
```

Sem `make`: `gcc -std=c11 -Wall -Wextra -pedantic main.c Listas/lista.c Pilhas/pilha.c -o compras`.
Mais detalhes no `README.md`.



## 1. Objetivo da aplicação

Programa para montar uma lista de compras. O usuário adiciona, remove e marca itens
como comprados, lista tudo e pode **desfazer** as últimas ações. A aplicação é simples contando com os TADs, seu encapsulamento e suas APIs.



## 2. Estruturas escolhidas e Justificativa

### 2.1 Lista (`Listas/lista.h`, `Listas/lista.c`)

Lista duplamente encadeada, **circular**, com **nó sentinela** e alocação dinâmica.

* A sentinela é um nó sem valor que fica entre o último e o primeiro elemento. Assim nunca existe `NULL` nas ligações e a lista vazia tem a sentinela apontando para si mesma. Inserir e remover funcionam do mesmo jeito em qualquer posição, sem casos especiais para a primeira ou a última.

* A lista de compras tem inserções e remoções em qualquer posição.
Numa lista encadeada, depois de localizar o nó, inserir ou remover custa Θ(1) e não desloca os outros elementos.

* No Encapsulamento temos a `lista.h`, que só declara os tipos      
incompletos `Lista` e `Iterador`. O `struct no`, a sentinela e o `struct iterador` existem apenas em `lista.c`.

* Indo para os Iteradores, as posições do meio são acessadas por `Iterador`, que guarda a lista e o nó atual. O iterador navega e acessa
 o valor; inserir e remover continuam sendo operações da lista (`lista_inserir_antes/depois`, `lista_remover`). 
  A lista confere se o iterador pertence a ela.


### 2.2 Pilha (`Pilhas/pilha.h`, `Pilhas/pilha.c`)

Pilha LIFO em **vetor dinâmico**, que é um armazenamento sequencial, no projeto vem com capacidade inicial 4. Quando enche, a capacidade **dobra** com `realloc`. O custo de empilhar é Θ(1) amortizado. O resultado do `realloc` vai para uma variável separada, se a realocação falhar, o vetor antigo
  continua válido e a pilha não é corrompida.

* O uso da pilha vai fazer com que o desfazer exige desfazer primeiro a ação mais recente, que é exatamente o comportamento LIFO.

* O vetor não encolhe e `pilha_limpar` mantém a capacidade: o histórico é pequeno, e reaproveitar o vetor evita novas alocações.




## 3. Como a aplicação usa as estruturas

| Menu | Lista | Pilha |
|---|---|---|
| Adicionar início/fim | `lista_inserir_inicio`, `lista_inserir_final` | `pilha_empilhar` (ADICIONAR) |
| Adicionar depois de outro | busca com iterador + `lista_inserir_depois` | `pilha_empilhar` (ADICIONAR) |
| Remover por nome | busca com iterador + `lista_remover` | `pilha_empilhar` (REMOVER, com o item) |
| Remover primeiro/último | `lista_remover_inicio`, `lista_remover_final` | `pilha_empilhar` (REMOVER) |
| Marcar comprado | busca com iterador + `iterador_alterar` | `pilha_empilhar` (MARCAR, com o estado antigo) |
| Listar | `lista_percorrer` | Não usa. |
| Desfazer | `lista_remover`, `lista_inserir_*` conforme o tipo | `pilha_desempilhar` |
| Ver histórico | Não usa. | `pilha_tamanho`, `pilha_capacidade`, `pilha_topo` |

Cada `Acao` guarda o tipo, o item e a posição na lista. Para desfazer:

* **ADICIONAR:** vai até a posição com um iterador e remove o item.

* **REMOVER:** reinsere o item na posição (início, fim ou antes do iterador na posição).

* **MARCAR:** volta o item ao estado antigo com `iterador_alterar`.

A aplicação usa **somente** as funções dos headers (`lista.h`, `pilha.h`), não acessa nós, vetor interno nem campos das estruturas.



## 4. API (resumo)

As funções que podem falhar devolvem **1** (sucesso) ou **0** (erro). Em caso de erro a estrutura permanece intacta. A descrição completa de cada função está nos comentários dos `.h`
(gere com `make docs`).

### Lista

| Função | O que faz | Complexidade |
|---|---|---|
| `lista_criar` / `lista_destruir` | cria / libera tudo | Θ(1) / Θ(n) |
| `lista_vazia`, `lista_tamanho` | consulta | Θ(1) |
| `lista_inserir_inicio/final` | insere nas extremidades | Θ(1) |
| `lista_remover_inicio/final` | remove nas extremidades | Θ(1) |
| `lista_percorrer` | chama uma função para cada elemento | Θ(n) |
| `lista_inicio` | cria um iterador no 1º elemento | Θ(1) |
| `lista_inserir_antes/depois` | insere junto ao elemento do iterador | Θ(1) |
| `lista_remover` | remove o elemento do iterador | Θ(1) |
| `iterador_valido/avancar/obter/alterar` | navega e acessa | Θ(1) |
| `iterador_destruir` | libera o iterador | Θ(1) |

### Pilha

| Função | O que faz | Complexidade |
|---|---|---|
| `pilha_criar` / `pilha_destruir` | cria / libera | Θ(1) |
| `pilha_empilhar` | coloca no topo (dobra o vetor se cheio) | Θ(1) amortizado |
| `pilha_desempilhar` | remove o topo | Θ(1) |
| `pilha_topo` | consulta o topo | Θ(1) |
| `pilha_vazia`, `pilha_tamanho`, `pilha_capacidade` | consulta | Θ(1) |
| `pilha_limpar` | esvazia, mantendo a capacidade | Θ(1) |

Localizar um item por nome é Θ(n) (percorre com iterador). Por isso
"adicionar depois de", "remover por nome", "marcar" e o próprio "desfazer", que vai até a posição guardada, custam Θ(n) no total, enquanto as operações nas extremidades custam Θ(1).



## 5. Gerenciamento de memória

Em **Lista** cada elemento é um nó alocado com `malloc` e liberado com `free` na remoção. `lista_destruir` libera todos os nós, a sentinela e a lista. `lista_criar` libera o que já alocou se uma das alocações falhar.

Com o **Iterador** é alocado em `lista_inicio` e liberado em `iterador_destruir`, que nunca toca nos nós. Quem cria o iterador é responsável por destruí-lo (a aplicação destrói em todos os caminhos inclusive quando o item não é encontrado).

Na **Pilha**, há um bloco para a estrutura e outro para o vetor, ambos liberados em `pilha_destruir`.

Em **Falhas de alocação**, toda função que aloca devolve 0 ou `NULL` e deixa a estrutura consistente. A aplicação avisa o usuário. Se não houver memória para registrar uma ação, o histórico é reiniciado (`pilha_limpar`) em vez de ficar inconsistente, e o aviso é mostrado.

Com os **Ponteiros nulos e estruturas vazias** todas as funções aceitam `NULL` e tratam lista/pilha vazia sem travar.

A `lista_remover` deixa inválido qualquer *outro* iterador que apontasse para o nó removido, e `lista_destruir` invalida todos os iteradores da lista. Isso está avisado no `.h`.



## 6. Testes

| Arquivo | O que verifica |
|---|---|
| `Testes/teste_lista.c` | operações nas pontas, ordem dos elementos, cópia do item, lista vazia, `NULL`, iteradores (avançar, obter, alterar, inserir antes/depois, remover), iterador de outra lista ou inválido, 2000 elementos |
| `Testes/teste_pilha.c` | ordem LIFO, topo sem remover, pilha vazia, `NULL`, dobra da capacidade, valores preservados ao crescer, `pilha_limpar` |
| `Testes/teste_falha_alocacao.c` | repete um cenário de uso fazendo cada `malloc`/`realloc` falhar, e confere que o código não trava, que o tamanho só cresce quando a inserção deu certo e que tudo pode ser destruído |

Os `Testes/falha_alocacao.h` redefine `malloc` e `realloc` (via
`-include` no `gcc`) para versões que contam as chamadas e devolvem `NULL` na chamada de número *k*. O teste roda o cenário uma vez só contando as alocações e depois uma vez para cada *k*. O `teste_lista` 138 verificações, `teste_pilha` 61 verificações, `teste_falha_alocacao`, 11 alocações no cenário da lista, 6 no da pilha, com 0 erros.



## 7. Limitações conhecidas

* Nomes com mais de 59 caracteres são cortados; nomes repetidos são permitidos e a busca devolve o
  primeiro.

* A comparação de nomes ignora maiúsculas/minúsculas só para letras ASCII (`Ã` e `ã` são diferentes).

* O histórico não é salvo em arquivo: ao sair, a lista e o histórico se perdem.
