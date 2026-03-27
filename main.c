#include "minhabib.h"
#include <stdio.h>

int main() {
  NoGenero *raiz = NULL;
  int opcao;

  printf("\n  === CATALOGO DE LIVROS POR GENERO ===\n");

  do {
    printf("\n  ---------------------\n");
    printf("  1 - Cadastrar genero\n");
    printf("  2 - Cadastrar livro\n");
    printf("  3 - Listar generos\n");
    printf("  4 - Listar livros de um genero\n");
    printf("  5 - Listar todos os livros\n");
    printf("  6 - Buscar livro por ID\n");
    printf("  7 - Editar livro\n");
    printf("  8 - Remover livro\n");
    printf("  9 - Remover genero\n");
    printf("  0 - Sair\n");
    printf("  ---------------------\n");
    printf("  Opcao: ");
    scanf("%d", &opcao);
    limparBuffer();

    switch (opcao) {
    case 1:
      cadastrarGenero(&raiz);
      break;
    case 2:
      cadastrarLivro(raiz);
      break;
    case 3:
      mostrarGeneros(raiz);
      break;
    case 4:
      mostrarLivrosGenero(raiz);
      break;
    case 5:
      mostrarTodos(raiz);
      break;
    case 6:
      buscarLivro(raiz);
      break;
    case 7:
      editarLivro(raiz);
      break;
    case 8:
      excluirLivro(raiz);
      break;
    case 9:
      excluirGenero(&raiz);
      break;
    case 0:
      liberarArvore(raiz);
      printf("\n  Ate mais!\n\n");
      break;
    default:
      printf("  Opcao invalida!\n");
    }
  } while (opcao != 0);

  return 0;
}
