#include "minhabib.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// funcao pra comparar strings sem diferenciar maiuscula de minuscula
int compararStr(const char *a, const char *b) {
  char bufA[100], bufB[100];
  int i;

  for (i = 0; a[i]; i++)
    bufA[i] = tolower((unsigned char)a[i]);
  bufA[i] = '\0';

  for (i = 0; b[i]; i++)
    bufB[i] = tolower((unsigned char)b[i]);
  bufB[i] = '\0';

  return strcmp(bufA, bufB);
}

// cria um novo no de genero
NoGenero *criarNoGenero(const char *genero) {
  NoGenero *novo = (NoGenero *)malloc(sizeof(NoGenero));
  if (novo == NULL) {
    printf("Erro ao alocar memoria!\n");
    return NULL;
  }
  strcpy(novo->genero, genero);
  novo->livros = NULL;
  novo->esq = NULL;
  novo->dir = NULL;

  return novo;
}

// insere genero na arvore BST
NoGenero *inserirGenero(NoGenero *raiz, const char *genero) {
  if (raiz == NULL)
    return criarNoGenero(genero);

  int cmp = compararStr(genero, raiz->genero);

  if (cmp < 0)
    raiz->esq = inserirGenero(raiz->esq, genero);
  else if (cmp > 0)
    raiz->dir = inserirGenero(raiz->dir, genero);

  return raiz;
}

// busca um genero na arvore
NoGenero *buscarGenero(NoGenero *raiz, const char *genero) {
  if (raiz == NULL)
    return NULL;

  int cmp = compararStr(genero, raiz->genero);

  if (cmp == 0)
    return raiz;
  else if (cmp < 0)
    return buscarGenero(raiz->esq, genero);
  return buscarGenero(raiz->dir, genero);
}

// acha o menor no (mais a esquerda)
NoGenero *menorNo(NoGenero *no) {
  while (no != NULL && no->esq != NULL)
    no = no->esq;
  return no;
}

// libera a lista de livros de um genero
void liberarLivros(Livro *livro) {
  Livro *temp;
  while (livro != NULL) {
    temp = livro;
    livro = livro->prox;
    free(temp);
  }
}

// remove um genero da arvore
NoGenero *removerGenero(NoGenero *raiz, const char *genero) {
  if (raiz == NULL)
    return NULL;

  int cmp = compararStr(genero, raiz->genero);
  
  if (cmp < 0) {
    raiz->esq = removerGenero(raiz->esq, genero);
  } else if (cmp > 0) {
    raiz->dir = removerGenero(raiz->dir, genero);
  } else {
    liberarLivros(raiz->livros);

    if (raiz->esq == NULL) {
      NoGenero *temp = raiz->dir;
      free(raiz);
      return temp;
    } else if (raiz->dir == NULL) {
      NoGenero *temp = raiz->esq;
      free(raiz);
      return temp;
    }

    NoGenero *sucessor = menorNo(raiz->dir);
    strcpy(raiz->genero, sucessor->genero);
    raiz->livros = sucessor->livros;
    sucessor->livros = NULL;
    raiz->dir = removerGenero(raiz->dir, sucessor->genero);
  }
  return raiz;
}

// lista todos os generos em ordem (percurso in-order)
void listarGeneros(NoGenero *raiz) {
  if (raiz == NULL)
    return;
  
  listarGeneros(raiz->esq);

  int count = 0;
  Livro *l = raiz->livros;
  while (l != NULL) {
    count++;
    l = l->prox;
  }
  printf("  - %s (%d livro%s)\n", raiz->genero, count, count != 1 ? "s" : "");

  listarGeneros(raiz->dir);
}

// libera toda a arvore da memoria
void liberarArvore(NoGenero *raiz) {
  if (raiz == NULL)
    return;
  liberarArvore(raiz->esq);
  liberarArvore(raiz->dir);
  liberarLivros(raiz->livros);
  free(raiz);
}

// insere um livro na lista de um genero
void inserirLivro(NoGenero *no, int id, const char *titulo, const char *autor, int ano) {
  if (no == NULL)
    return;

  Livro *novo = (Livro *)malloc(sizeof(Livro));
  if (novo == NULL) {
    printf("Erro ao alocar memoria!\n");
    return;
  }

  novo->id = id;
  strcpy(novo->titulo, titulo);
  strcpy(novo->autor, autor);
  novo->ano = ano;
  
  novo->prox = no->livros;
  no->livros = novo;
}

// mostra os livros de um genero
void listarLivros(NoGenero *no) {
  if (no == NULL || no->livros == NULL) {
    printf("  Nenhum livro neste genero.\n");
    return;
  }

  printf("  ID  | Titulo                         | Autor                          | Ano\n");
  printf("  ----+--------------------------------+--------------------------------+------\n");

  Livro *l = no->livros;
  while (l != NULL) {
    printf("  %-4d| %-30s | %-30s | %d\n", l->id, l->titulo, l->autor, l->ano);
    l = l->prox;
  }
}

// busca um livro pelo id em toda a arvore
Livro *buscarLivroPorId(NoGenero *raiz, int id, NoGenero **generoEncontrado) {
  if (raiz == NULL)
    return NULL;

  Livro *l = raiz->livros;
  while (l != NULL) {
    if (l->id == id) {
      if (generoEncontrado != NULL)
        *generoEncontrado = raiz;
      return l;
    }
    l = l->prox;
  }

  Livro *encontrado = buscarLivroPorId(raiz->esq, id, generoEncontrado);
  if (encontrado != NULL)
    return encontrado;

  return buscarLivroPorId(raiz->dir, id, generoEncontrado);
}

// remove um livro da lista pelo id
int removerLivro(NoGenero *no, int id) {
  if (no == NULL || no->livros == NULL)
    return 0;

  if (no->livros->id == id) {
    Livro *temp = no->livros;
    no->livros = no->livros->prox;
    free(temp);
    return 1;
  }

  Livro *ant = no->livros;
  Livro *atual = ant->prox;
  while (atual != NULL) {
    if (atual->id == id) {
      ant->prox = atual->prox;
      free(atual);
      return 1;
    }
    ant = atual;
    atual = atual->prox;
  }
  return 0;
}

// atualiza os dados de um livro
void atualizarLivro(Livro *livro, const char *novoTitulo, const char *novoAutor, int novoAno) {
  if (livro == NULL)
    return;

  if (novoTitulo != NULL && strlen(novoTitulo) > 0)
    strcpy(livro->titulo, novoTitulo);
  
  if (novoAutor != NULL && strlen(novoAutor) > 0)
    strcpy(livro->autor, novoAutor);
  
  if (novoAno > 0)
    livro->ano = novoAno;
}

// lista todos os livros de todos os generos
void listarTodosLivros(NoGenero *raiz) {
  if (raiz == NULL)
    return;

  listarTodosLivros(raiz->esq);

  if (raiz->livros != NULL) {
    printf("\n  --- Genero: %s ---\n", raiz->genero);
    listarLivros(raiz);
  }

  listarTodosLivros(raiz->dir);
}

// acha o maior id na arvore toda
int maiorId(NoGenero *raiz) {
  if (raiz == NULL)
    return 0;

  int maior = 0;
  Livro *l = raiz->livros;
  while (l != NULL) {
    if (l->id > maior)
      maior = l->id;
    l = l->prox;
  }

  int e = maiorId(raiz->esq);
  int d = maiorId(raiz->dir);
  
  if (e > maior)
    maior = e;
  if (d > maior)
    maior = d;

  return maior;
}

// retorna o proximo id disponivel
int proximoId(NoGenero *raiz) {
  return maiorId(raiz) + 1;
}

// =============================================
//  funcoes do menu (interacao com o usuario)
// =============================================

// limpa o buffer do teclado
void limparBuffer() {
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

// le uma string e tira o enter do final
void lerString(char *dest, int tam) {
  fgets(dest, tam, stdin);
  dest[strcspn(dest, "\n")] = '\0';
}

void cadastrarGenero(NoGenero **raiz) {
  char genero[50];
  printf("\n  Nome do genero: ");
  lerString(genero, 50);

  if (strlen(genero) == 0) {
    printf("  Nome nao pode ser vazio!\n");
    return;
  }

  if (buscarGenero(*raiz, genero) != NULL) {
    printf("  Genero '%s' ja existe!\n", genero);
    return;
  }

  *raiz = inserirGenero(*raiz, genero);
  printf("  Genero '%s' cadastrado!\n", genero);
}

void cadastrarLivro(NoGenero *raiz) {
  if (raiz == NULL) {
    printf("\n  Cadastre um genero primeiro!\n");
    return;
  }

  char genero[50], titulo[100], autor[100];
  int ano;

  printf("\n  Generos disponiveis:\n");
  listarGeneros(raiz);

  printf("\n  Digite o genero: ");
  lerString(genero, 50);

  NoGenero *no = buscarGenero(raiz, genero);
  if (no == NULL) {
    printf("  Genero nao encontrado!\n");
    return;
  }

  printf("  Titulo do livro: ");
  lerString(titulo, 100);
  if (strlen(titulo) == 0) {
    printf("  Titulo nao pode ser vazio!\n");
    return;
  }

  printf("  Autor: ");
  lerString(autor, 100);
  if (strlen(autor) == 0) {
    printf("  Autor nao pode ser vazio!\n");
    return;
  }

  printf("  Ano: ");
  scanf("%d", &ano);
  limparBuffer();

  int id = proximoId(raiz);
  inserirLivro(no, id, titulo, autor, ano);
  printf("  Livro cadastrado com ID %d!\n", id);
}

void mostrarGeneros(NoGenero *raiz) {
  if (raiz == NULL) {
    printf("\n  Nenhum genero cadastrado.\n");
    return;
  }
  printf("\n  Generos:\n");
  listarGeneros(raiz);
}

void mostrarLivrosGenero(NoGenero *raiz) {
  if (raiz == NULL) {
    printf("\n  Nenhum genero cadastrado.\n");
    return;
  }

  char genero[50];
  printf("\n  Generos disponiveis:\n");
  listarGeneros(raiz);

  printf("\n  Digite o genero: ");
  lerString(genero, 50);

  NoGenero *no = buscarGenero(raiz, genero);
  if (no == NULL) {
    printf("  Genero nao encontrado!\n");
    return;
  }

  printf("\n  Livros de '%s':\n", no->genero);
  listarLivros(no);
}

void mostrarTodos(NoGenero *raiz) {
  if (raiz == NULL) {
    printf("\n  Nenhum livro cadastrado.\n");
    return;
  }
  listarTodosLivros(raiz);
}

void buscarLivro(NoGenero *raiz) {
  int id;
  printf("\n  ID do livro: ");
  scanf("%d", &id);
  limparBuffer();

  NoGenero *genero = NULL;
  Livro *livro = buscarLivroPorId(raiz, id, &genero);

  if (livro == NULL) {
    printf("  Livro nao encontrado!\n");
    return;
  }

  printf("\n  Livro encontrado:\n");
  printf("  ID: %d\n", livro->id);
  printf("  Titulo: %s\n", livro->titulo);
  printf("  Autor: %s\n", livro->autor);
  printf("  Ano: %d\n", livro->ano);
  printf("  Genero: %s\n", genero->genero);
}

void editarLivro(NoGenero *raiz) {
  int id;
  printf("\n  ID do livro: ");
  scanf("%d", &id);
  limparBuffer();

  NoGenero *genero = NULL;
  Livro *livro = buscarLivroPorId(raiz, id, &genero);

  if (livro == NULL) {
    printf("  Livro nao encontrado!\n");
    return;
  }

  printf("\n  Dados atuais:\n");
  printf("  Titulo: %s\n", livro->titulo);
  printf("  Autor: %s\n", livro->autor);
  printf("  Ano: %d\n", livro->ano);

  printf("\n  (aperte ENTER pra manter o valor atual)\n");

  char novoTitulo[100], novoAutor[100], anoStr[20];
  int novoAno = 0;

  printf("  Novo titulo: ");
  lerString(novoTitulo, 100);

  printf("  Novo autor: ");
  lerString(novoAutor, 100);

  printf("  Novo ano: ");
  lerString(anoStr, 20);
  if (strlen(anoStr) > 0)
    novoAno = atoi(anoStr);

  atualizarLivro(livro, novoTitulo, novoAutor, novoAno);
  printf("  Livro atualizado!\n");
}

void excluirLivro(NoGenero *raiz) {
  int id;
  printf("\n  ID do livro: ");
  scanf("%d", &id);
  limparBuffer();

  NoGenero *genero = NULL;
  Livro *livro = buscarLivroPorId(raiz, id, &genero);

  if (livro == NULL) {
    printf("  Livro nao encontrado!\n");
    return;
  }

  char resp;
  printf("  Remover '%s'? (s/n): ", livro->titulo);
  scanf(" %c", &resp);
  limparBuffer();

  if (resp == 's' || resp == 'S') {
    removerLivro(genero, id);
    printf("  Livro removido!\n");
  } else {
    printf("  Cancelado.\n");
  }
}

void excluirGenero(NoGenero **raiz) {
  if (*raiz == NULL) {
    printf("\n  Nenhum genero cadastrado.\n");
    return;
  }

  char genero[50];
  printf("\n  Generos:\n");
  listarGeneros(*raiz);

  printf("\n  Genero pra remover: ");
  lerString(genero, 50);

  if (buscarGenero(*raiz, genero) == NULL) {
    printf("  Genero nao encontrado!\n");
    return;
  }

  char resp;
  printf("  Todos os livros serao apagados! Confirma? (s/n): ");
  scanf(" %c", &resp);
  limparBuffer();

  if (resp == 's' || resp == 'S') {
    *raiz = removerGenero(*raiz, genero);
    printf("  Genero removido!\n");
  } else {
    printf("  Cancelado.\n");
  }
}
