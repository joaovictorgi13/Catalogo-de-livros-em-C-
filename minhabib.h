#ifndef MINHABIB_H
#define MINHABIB_H

// struct do livro
typedef struct Livro {
  int id;
  char titulo[100];
  char autor[100];
  int ano;
  struct Livro *prox;
} Livro;

// struct do no da arvore (genero)
typedef struct NoGenero {
  char genero[50];
  Livro *livros;
  struct NoGenero *esq;
  struct NoGenero *dir;
} NoGenero;

// funcoes da arvore
NoGenero *criarNoGenero(const char *genero);
NoGenero *inserirGenero(NoGenero *raiz, const char *genero);
NoGenero *buscarGenero(NoGenero *raiz, const char *genero);
NoGenero *removerGenero(NoGenero *raiz, const char *genero);
void listarGeneros(NoGenero *raiz);
void liberarArvore(NoGenero *raiz);

// funcoes dos livros
void inserirLivro(NoGenero *no, int id, const char *titulo, const char *autor,
                  int ano);
void listarLivros(NoGenero *no);
Livro *buscarLivroPorId(NoGenero *raiz, int id, NoGenero **generoEncontrado);
int removerLivro(NoGenero *no, int id);
void atualizarLivro(Livro *livro, const char *novoTitulo, const char *novoAutor,
                    int novoAno);
void listarTodosLivros(NoGenero *raiz);
int proximoId(NoGenero *raiz);

// funcoes do menu
void limparBuffer();
void lerString(char *dest, int tam);
void cadastrarGenero(NoGenero **raiz);
void cadastrarLivro(NoGenero *raiz);
void mostrarGeneros(NoGenero *raiz);
void mostrarLivrosGenero(NoGenero *raiz);
void mostrarTodos(NoGenero *raiz);
void buscarLivro(NoGenero *raiz);
void editarLivro(NoGenero *raiz);
void excluirLivro(NoGenero *raiz);
void excluirGenero(NoGenero **raiz);

#endif
