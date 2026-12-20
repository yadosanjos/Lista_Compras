# Makefile do projeto Lista de Compras.
# Uso, na pasta do projeto:  make | make test | make test-falha | make docs | make clean
# No Windows (MinGW/MSYS2), use mingw32-make no lugar de make.

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -g

ifeq ($(OS),Windows_NT)
    EXE =.exe
    SAN =
else
    EXE =
    # Detecta vazamentos e acessos inválidos, não funciona no MinGW; use Linux ou WSL.
    SAN = -fsanitize=address,undefined
endif

LISTA  = Listas/lista.c
PILHA  = Pilhas/pilha.c
FALHA  = Testes/falha_alocacao.c

.PHONY: all run test test-falha docs clean

all: compras$(EXE)

compras$(EXE): main.c $(LISTA) $(PILHA)
	$(CC) $(CFLAGS) main.c $(LISTA) $(PILHA) -o $@

run: compras$(EXE)
	"$(CURDIR)/compras$(EXE)"

teste_lista$(EXE): Testes/teste_lista.c $(LISTA)
	$(CC) $(CFLAGS) $(SAN) Testes/teste_lista.c $(LISTA) -o $@

teste_pilha$(EXE): Testes/teste_pilha.c $(PILHA)
	$(CC) $(CFLAGS) $(SAN) Testes/teste_pilha.c $(PILHA) -o $@

# Testes unitários da lista e da pilha.
test: teste_lista$(EXE) teste_pilha$(EXE)
	"$(CURDIR)/teste_lista$(EXE)"
	"$(CURDIR)/teste_pilha$(EXE)"

# Faz cada alocação, malloc/realloc, falhar, uma de cada vez.
# O -include troca malloc/realloc pelas versões que podem falhar de propósito.
teste_falha_alocacao$(EXE): Testes/teste_falha_alocacao.c $(FALHA) $(LISTA) $(PILHA)
	$(CC) $(CFLAGS) $(SAN) -include Testes/falha_alocacao.h \
	    Testes/teste_falha_alocacao.c $(FALHA) $(LISTA) $(PILHA) -o $@

test-falha: teste_falha_alocacao$(EXE)
	"$(CURDIR)/teste_falha_alocacao$(EXE)"

# Gera a documentação HTML em docs/html (precisa do Doxygen).
docs:
	doxygen Doxyfile

clean:
	$(RM) compras compras.exe teste_lista teste_lista.exe teste_pilha teste_pilha.exe \
	    teste_falha_alocacao teste_falha_alocacao.exe *.o Listas/*.o Pilhas/*.o
