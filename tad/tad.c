#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Domínio do TAD: Avaliação de uma cafeteria com o nome do avaliador e a sua
// avaliação (de 1 a 5). O TAD permite adicionar, mostrar, buscar, atualizar e
// remover avaliações, além de gerar um relatório com a quantidade de
// avaliações, média das notas, votos por nota, maior e menor nota.

typedef struct ListaCafeteria {
  char *nomeAvaliador;
  int avaliacao;
  struct ListaCafeteria *proximo;
} ListaCafeteria;

ListaCafeteria *novoNo(char *nomeAvaliador, int avaliacao);

ListaCafeteria *inserirFinal(ListaCafeteria *lista, char *nomeAvaliador,
                             int avaliacao);

ListaCafeteria *deletar(ListaCafeteria *lista, int posicao);

ListaCafeteria *atualizar(ListaCafeteria *lista, char *nomeAvaliador,
                          int avaliacao, int posicao);

void buscarPorNome(ListaCafeteria *lista, char *nome);

void mostrarListar(ListaCafeteria *lista);

int quantidadeDaLista(ListaCafeteria *lista);

void liberarLista(ListaCafeteria *lista);

void pausar(void);

int main(void) {
  int avaliacoesDaCafeteria[10];
  int quantidadeDeAvaliacoesDaCafeteria = 0;

  ListaCafeteria *listaDeAvaliacoes = NULL;

  do {
    printf("\n=== Avaliações da cafeteria ===\n");
    printf("Escolha uma opção:\n");
    printf("1. Adicionar avaliação\n");
    printf("2. Mostrar avaliações\n");
    printf("3. Buscar avaliação\n");
    printf("4. Atualizar avaliação\n");
    printf("5. Remover avaliação\n");
    printf("6. Relatório\n");
    printf("7. Sair\n");

    int opcao;
    printf("Opção: ");
    scanf("%d", &opcao);
    int continuar;

    switch (opcao) {
    case 1: {
      char nomeAvaliador[100];
      printf("\nDigite o nome do avaliador: ");
      scanf(" %99[^\n]", nomeAvaliador);

      int avaliacao;
      bool avaliacaoValida;

      do {
        printf("\nQual é a avaliação para a cafeteria (de 1 a 5)? ");
        scanf("%d", &avaliacao);

        avaliacaoValida = avaliacao >= 1 && avaliacao <= 5;

        if (avaliacaoValida) {
          listaDeAvaliacoes =
              inserirFinal(listaDeAvaliacoes, nomeAvaliador, avaliacao);

          printf("\nAvaliação adicionada com sucesso!\n");
        } else {
          printf("\nA avaliação deve ser um número de 1 a 5.\n");
          printf("Tente novamente.\n");
        }

      } while (!avaliacaoValida);

      pausar();

      break;
    }
    case 2:
      mostrarListar(listaDeAvaliacoes);

      pausar();

      break;
    case 3: {
      int avaliacaoBuscada;
      bool avaliacaoBuscadaValida;
      bool encontrou = false;

      do {
        printf("\nDigite a avaliação que deseja buscar (de 1 a 5): ");
        scanf("%d", &avaliacaoBuscada);

        avaliacaoBuscadaValida = avaliacaoBuscada >= 1 && avaliacaoBuscada <= 5;

        if (!avaliacaoBuscadaValida) {
          printf("A avaliação deve ser um número de 1 a 5. Tente novamente.\n");
        }
      } while (!avaliacaoBuscadaValida);

      for (int i = 0; i < quantidadeDeAvaliacoesDaCafeteria; i++) {
        if (avaliacoesDaCafeteria[i] == avaliacaoBuscada) {
          printf("Avaliação %d encontrada na posição %d\n", avaliacaoBuscada,
                 i);

          encontrou = true;
        }
      }

      if (!encontrou) {
        printf("Avaliação %d não encontrada\n", avaliacaoBuscada);
      }

      do {
        printf("\nDigite 1 para voltar ao menu: ");
        scanf("%d", &continuar);

      } while (continuar != 1);

      break;
    }
    case 4:
      if (quantidadeDeAvaliacoesDaCafeteria == 0) {
        printf("\nAinda não há avaliações cadastradas.\n");
      } else {
        printf("\nQual avaliação você gostaria de modificar?\n");

        for (int i = 0; i < quantidadeDeAvaliacoesDaCafeteria; i++) {
          printf("Avaliação na posição %d: %d\n", i, avaliacoesDaCafeteria[i]);
        }

        int valorPosicaoModificado;
        bool posicaoValida;

        do {
          printf("\nDigite a posição da avaliação que deseja modificar: ");
          scanf("%d", &valorPosicaoModificado);

          posicaoValida =
              valorPosicaoModificado >= 0 &&
              valorPosicaoModificado < quantidadeDeAvaliacoesDaCafeteria;

          if (!posicaoValida) {
            printf("Posição inválida. Digite uma posição listada acima.\n");
          }
        } while (!posicaoValida);

        int novaAvaliacao;
        bool novaAvaliacaoValida;

        do {
          printf("\nDigite a nova avaliação (de 1 a 5): ");
          scanf("%d", &novaAvaliacao);

          novaAvaliacaoValida = novaAvaliacao >= 1 && novaAvaliacao <= 5;

          if (novaAvaliacaoValida) {
            avaliacoesDaCafeteria[valorPosicaoModificado] = novaAvaliacao;

            printf("\nAvaliação atualizada com sucesso.\n");
          } else {
            printf("\nA avaliação deve ser um número de 1 a 5.\n");
            printf("Tente novamente.\n");
          }
        } while (!novaAvaliacaoValida);
      }

      do {
        printf("\nDigite 1 para voltar ao menu: ");
        scanf("%d", &continuar);

      } while (continuar != 1);

      break;
    case 5:
      if (quantidadeDeAvaliacoesDaCafeteria == 0) {
        printf("\nAinda não foi realizada nenhuma avaliação.\n");
      } else {
        printf("\nDigite 1 para confirmar ou 2 para cancelar a remoção: ");

        int confirmacao;
        bool confirmacaoValida;

        do {
          printf("\nConfirmação: ");
          scanf("%d", &confirmacao);

          confirmacaoValida = confirmacao == 1 || confirmacao == 2;

          if (confirmacao == 1) {
            quantidadeDeAvaliacoesDaCafeteria--;
            avaliacoesDaCafeteria[quantidadeDeAvaliacoesDaCafeteria] = 0;

            printf("\nAvaliação removida com sucesso.\n");
            printf("Avaliações restantes no vetor:\n");

            if (quantidadeDeAvaliacoesDaCafeteria == 0) {
              printf("Nenhuma avaliação cadastrada.\n");
            } else {
              for (int i = 0; i < quantidadeDeAvaliacoesDaCafeteria; i++) {
                printf("Posição %d: %d\n", i, avaliacoesDaCafeteria[i]);
              }
            }

            do {
              printf("\nDigite 1 para voltar ao menu: ");
              scanf("%d", &continuar);
            } while (continuar != 1);
          }

          else if (confirmacao == 2) {
            printf("\nOperação cancelada. Voltando ao menu principal.\n");
          }

          else {
            printf("Opção inválida. Digite 1 para confirmar ou 2 para "
                   "cancelar.\n");
          }
        } while (!confirmacaoValida);
      }

      break;
    case 6:
      int quantidadeDeAvaliacoes = quantidadeDaLista(listaDeAvaliacoes);

      printf("\n=== Relatório das avaliações ===\n");
      printf("Quantidade de avaliações: %d\n", quantidadeDeAvaliacoes);

      if (quantidadeDeAvaliacoes == 0) {
        printf("Ainda não há avaliações para calcular o relatório.\n");
      } else {
        int votosPorNota[5] = {0};
        float somaDasAvaliacoes = 0;
        int maiorAvaliacao = listaDeAvaliacoes->avaliacao;
        int menorAvaliacao = listaDeAvaliacoes->avaliacao;

        ListaCafeteria *atual = listaDeAvaliacoes;

        while (atual != NULL) {
          int nota = atual->avaliacao;

          votosPorNota[nota - 1]++;
          somaDasAvaliacoes += nota;

          if (nota > maiorAvaliacao) {
            maiorAvaliacao = nota;
          }

          if (nota < menorAvaliacao) {
            menorAvaliacao = nota;
          }

          atual = atual->proximo;
        }

        printf("Média das notas: %.2f\n",
               somaDasAvaliacoes / quantidadeDeAvaliacoes);
        printf("Votos por nota:\n");

        for (int nota = 1; nota <= 5; nota++) {
          printf("  Nota %d: %d voto(s)\n", nota, votosPorNota[nota - 1]);
        }

        printf("Maior nota: %d\n", maiorAvaliacao);
        printf("Menor nota: %d\n", menorAvaliacao);
      }

      pausar();

      break;
    case 7:
      printf("\nSaindo...\n");

      liberarLista(listaDeAvaliacoes);

      return 0;
    default:
      printf("\nOpção inválida. Escolha uma opção de 1 a 7.\n");
    }
  } while (true);
}

ListaCafeteria *novoNo(char *nomeAvaliador, int avaliacao) {
  ListaCafeteria *novo = malloc(sizeof(*novo));

  if (novo == NULL) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  novo->nomeAvaliador = malloc(strlen(nomeAvaliador) + 1);

  if (novo->nomeAvaliador == NULL) {
    free(novo);
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  strcpy(novo->nomeAvaliador, nomeAvaliador);

  novo->avaliacao = avaliacao;
  novo->proximo = NULL;

  return novo;
}

ListaCafeteria *inserirFinal(ListaCafeteria *lista, char *nomeAvaliador,
                             int avaliacao) {
  ListaCafeteria *novo = novoNo(nomeAvaliador, avaliacao);

  if (lista == NULL) {
    return novo; // A lista estava vazia, o novo nó se torna o primeiro.
  }

  ListaCafeteria *atual = lista;

  while (atual->proximo != NULL) {
    atual = atual->proximo;
  }

  atual->proximo = novo;

  return lista; // O início da lista continua sendo o mesmo.
}

ListaCafeteria *deletar(ListaCafeteria *lista, int posicao) {
  if (lista == NULL || posicao < 0) {
    return lista;
  }

  else if (posicao == 0) {
    ListaCafeteria *novoInicio = lista->proximo;
    free(lista->nomeAvaliador);
    free(lista);
    return novoInicio;
  }

  else {
    ListaCafeteria *atual = lista;

    for (int i = 0; i < posicao - 1 && atual != NULL; i++) {
      atual = atual->proximo;
    }

    if (atual == NULL || atual->proximo == NULL) {
      return lista;
    }

    ListaCafeteria *noParaDeletar = atual->proximo;
    atual->proximo = noParaDeletar->proximo;

    free(noParaDeletar->nomeAvaliador);
    free(noParaDeletar);

    return lista;
  }
}

ListaCafeteria *atualizar(ListaCafeteria *lista, char *nomeAvaliador,
                          int avaliacao, int posicao) {
  if (posicao < 0 || lista == NULL) {
    return lista;
  }

  ListaCafeteria *atual = lista;

  for (int i = 0; i < posicao && atual != NULL; i++) {
    atual = atual->proximo;
  }

  if (atual == NULL) {
    return lista;
  }

  char *novoNome = malloc(strlen(nomeAvaliador) + 1);

  if (novoNome == NULL) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }

  strcpy(novoNome, nomeAvaliador);
  free(atual->nomeAvaliador);

  atual->nomeAvaliador = novoNome;
  atual->avaliacao = avaliacao;

  return lista;
}

void buscarPorNome(ListaCafeteria *lista, char *nome) {
  ListaCafeteria *atual = lista;

  int encontrado = 0;

  for (int posicao = 0; atual != NULL; posicao++) {
    if (strcmp(atual->nomeAvaliador, nome) == 0) {

      printf("\nAvaliador encontrado na posição %d:\n", posicao);
      printf("Nome: %s\n", atual->nomeAvaliador);
      printf("Avaliação: %d\n", atual->avaliacao);

      encontrado = 1;
    }

    atual = atual->proximo;
  }

  if (!encontrado) {
    printf("\nAvaliador com nome '%s' não encontrado na lista.\n", nome);
  }
}

void mostrarListar(ListaCafeteria *lista) {
  ListaCafeteria *atual = lista;

  if (lista == NULL) {
    printf("\nAinda não há avaliações cadastradas.\n");
  }

  else {
    int posicao = 0;

    while (atual != NULL) {
      printf("\nPosição: %d\n", posicao);
      printf("Nome do avaliador: %s\n", atual->nomeAvaliador);
      printf("Avaliação: %d\n", atual->avaliacao);

      atual = atual->proximo;
      posicao++;
    }
  }
}

int quantidadeDaLista(ListaCafeteria *lista) {
  int quantidade = 0;

  ListaCafeteria *atual = lista;

  while (atual != NULL) {
    quantidade++;
    atual = atual->proximo;
  }

  return quantidade;
}

void liberarLista(ListaCafeteria *lista) {
  ListaCafeteria *atual = lista;

  while (atual != NULL) {
    ListaCafeteria *proximo = atual->proximo;
    free(atual->nomeAvaliador);
    free(atual);
    atual = proximo;
  }
}

void pausar(void) {
  int c;
  while ((c = getchar()) != '\n' && c != EOF) {
  }

  printf("\nPressione Enter para voltar ao menu...");
  getchar();
}
