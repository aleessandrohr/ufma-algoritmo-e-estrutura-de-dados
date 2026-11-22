#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Lista {
  char *nome;
  int valor;
  struct Lista *proximo;
} Lista;

Lista *inserir(Lista *lista, char *nome, int valor, int posicao);
Lista *deletar(Lista *lista, int posicao);
Lista *atualizar(Lista *lista, char *nome, int valor, int posicao);
void buscarPorNome(Lista *lista, char *nome);
void listar(Lista *lista);
void quantidadeDaLista(Lista *lista);
void liberarLista(Lista *lista);

int main(void) {
  Lista *alunoComNota = NULL;

  printf("Pressione Enter para inserir os alunos...\n");
  getchar(); // Aguarda o usuário pressionar Enter antes de inserir os alunos

  alunoComNota = inserir(alunoComNota, "João", 85, 0);
  alunoComNota = inserir(alunoComNota, "Maria", 90, 1);
  alunoComNota = inserir(alunoComNota, "Pedro", 78, 1);

  printf("Lista após as inserções:\n");
  listar(alunoComNota);
  quantidadeDaLista(alunoComNota);

  printf("\nPressione Enter para atualizar a nota de Pedro (posição 1) para "
         "92...\n");
  getchar();

  alunoComNota = atualizar(alunoComNota, "Pedro", 92, 1);

  listar(alunoComNota);

  printf("\nPressione Enter para buscar Pedro pelo nome...\n");
  getchar();
  buscarPorNome(alunoComNota, "Pedro");

  printf("\nPressione Enter para remover Maria do final da lista...\n");
  getchar();

  alunoComNota = deletar(alunoComNota, -1);

  printf("\nLista após a remoção:\n");
  listar(alunoComNota);
  quantidadeDaLista(alunoComNota);

  printf("\nPressione Enter para liberar a lista...\n");
  getchar(); // Aguarda o usuário pressionar Enter antes de liberar a lista

  liberarLista(alunoComNota);

  return EXIT_SUCCESS;
}

Lista *inserir(Lista *lista, char *nome, int valor, int posicao) {
  if (posicao < -1) {
    return NULL;
  }

  Lista *novo = malloc(sizeof *novo);

  if (novo == NULL) {
    return NULL;
  }

  novo->nome = nome; // O texto precisa continuar válido enquanto o nó existir.
  novo->valor = valor;
  novo->proximo = NULL;

  if (posicao == 0) {
    novo->proximo = lista;

    return novo; // O novo nó se torna o primeiro da lista.
  }

  Lista *atual = lista;

  if (posicao == -1) {
    while (atual->proximo != NULL) {
      atual = atual->proximo;
    }

    atual->proximo = novo;
  } else {

    for (int i = 0; i < posicao - 1 && atual != NULL; i++) {
      atual = atual->proximo;
    }

    if (atual == NULL) {
      free(novo);

      return NULL; // A posição está depois do final da lista.
    }

    novo->proximo = atual->proximo;
    atual->proximo = novo;
  }

  return lista; // O início da lista continua sendo o mesmo.
}

Lista *deletar(Lista *lista, int posicao) {
  if (posicao < -1 || lista == NULL) {
    return NULL;
  }

  Lista *atual = lista;

  if (posicao == 0) {
    Lista *novoInicio = atual->proximo;

    free(atual);

    return novoInicio; // O início da lista mudou.
  }

  if (posicao == -1) {
    while (atual->proximo != NULL && atual->proximo->proximo != NULL) {
      atual = atual->proximo;
    }

    if (atual->proximo != NULL) {
      free(atual->proximo);

      atual->proximo = NULL;
    }
  } else {
    for (int i = 0; i < posicao - 1 && atual != NULL; i++) {
      atual = atual->proximo;
    }

    if (atual == NULL || atual->proximo == NULL) {
      return NULL; // A posição está depois do final da lista.
    }

    Lista *noParaDeletar = atual->proximo;
    atual->proximo = noParaDeletar->proximo;

    free(noParaDeletar);
  }

  return lista; // O início da lista continua sendo o mesmo.
}

Lista *atualizar(Lista *lista, char *nome, int valor, int posicao) {
  if (posicao < 0 || lista == NULL) {
    return NULL;
  }

  Lista *atual = lista;

  for (int i = 0; i < posicao && atual != NULL; i++) {
    atual = atual->proximo;
  }

  if (atual == NULL) {
    return NULL; // A posição está depois do final da lista.
  }

  atual->nome = nome; // O texto precisa continuar válido enquanto o nó existir.
  atual->valor = valor;

  return lista;
}

void buscarPorNome(Lista *lista, char *nome) {
  Lista *atual = lista;

  int encontrado = 0;

  for (int posicao = 0; atual != NULL; posicao++) {
    if (strcmp(atual->nome, nome) == 0) {
      printf("Aluno encontrado na posição %d: Nome: %s, Valor: %d\n", posicao,
             atual->nome, atual->valor);

      encontrado = 1;
    }

    atual = atual->proximo;
  }

  if (!encontrado) {
    printf("Aluno com nome '%s' não encontrado na lista.\n", nome);
  }
}

void listar(Lista *lista) {
  Lista *atual = lista;

  while (atual != NULL) {
    printf("Nome: %s, Valor: %d\n", atual->nome, atual->valor);

    atual = atual->proximo; // Avança para o próximo elemento
  }
}

void quantidadeDaLista(Lista *lista) {
  int quantidade = 0;
  Lista *atual = lista;

  while (atual != NULL) {
    quantidade++;
    atual = atual->proximo;
  }

  printf("Quantidade de elementos na lista: %d\n", quantidade);
}

void liberarLista(Lista *lista) {
  while (lista != NULL) {
    Lista *proximo = lista->proximo;

    free(lista);

    lista = proximo;
  }
}
