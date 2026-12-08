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

ListaCafeteria *atualizar(ListaCafeteria *lista, char *nomeAvaliador, int avaliacao, int posicao);

void buscarPorNome(ListaCafeteria *lista, char *nome);

void mostrarListar(ListaCafeteria *lista);

void quantidadeDaLista(ListaCafeteria *lista);

void liberarLista(ListaCafeteria *lista);

int main(void) {
  int avaliacoesDaCafeteria[10];
  int quantidadeDeAvaliacoesDaCafeteria = 0;

  do {
    printf("\n=== Avaliações da cafeteria ===\n");
    printf("Escolha uma opção:\n");
    printf("1. Adicionar avaliação\n");
    printf("2. Mostrar avaliações\n");
    printf("3. Buscar avaliação\n");
    printf("4. Atualizar avaliação\n");
    printf("5. Remover última avaliação feita\n");
    printf("6. Relatório\n");
    printf("7. Sair\n");

    int opcao;
    printf("Opção: ");
    scanf("%d", &opcao);
    int continuar;

    switch (opcao) {
    case 1: {
      int avaliacao;

      if (quantidadeDeAvaliacoesDaCafeteria >= 10) {
        printf("\nLimite de 10 avaliações atingido.\n");
      }

      else {
        bool avaliacaoValida;

        do {
          printf("\nQual é a sua avaliação para a cafeteria (de 1 a 5)? ");
          scanf("%d", &avaliacao);

          avaliacaoValida = avaliacao >= 1 && avaliacao <= 5;

          if (avaliacaoValida) {
            avaliacoesDaCafeteria[quantidadeDeAvaliacoesDaCafeteria] =
                avaliacao;
            quantidadeDeAvaliacoesDaCafeteria++;

            printf("\nAvaliação adicionada com sucesso!\n");
          } else {
            printf("\nA avaliação deve ser um número de 1 a 5.\n");
            printf("Tente novamente.\n");
          }

        } while (!avaliacaoValida);

        do {
          printf("\nDigite 1 para voltar ao menu: ");
          scanf("%d", &continuar);

        } while (continuar != 1);
      }

      break;
    }
    case 2:
      for (int i = 0; i < quantidadeDeAvaliacoesDaCafeteria; i++) {
        printf("Avaliação na posição %d: %d\n", i, avaliacoesDaCafeteria[i]);
      }

      if (quantidadeDeAvaliacoesDaCafeteria == 0) {
        printf("\nAinda não há avaliações cadastradas.\n");
      }

      do {
        printf("\nDigite 1 para voltar ao menu: ");
        scanf("%d", &continuar);

      } while (continuar != 1);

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
      printf("\n=== Relatório das avaliações ===\n");
      printf("Quantidade de avaliações: %d\n",
             quantidadeDeAvaliacoesDaCafeteria);

      if (quantidadeDeAvaliacoesDaCafeteria == 0) {
        printf("Ainda não há avaliações para calcular o relatório.\n");
      } else {
        int votosPorNota[5] = {0};
        float somaDasAvaliacoes = 0;
        int maiorAvaliacao = avaliacoesDaCafeteria[0];
        int menorAvaliacao = avaliacoesDaCafeteria[0];

        for (int i = 0; i < quantidadeDeAvaliacoesDaCafeteria; i++) {
          int nota = avaliacoesDaCafeteria[i];

          votosPorNota[nota - 1]++;
          somaDasAvaliacoes += nota;

          if (nota > maiorAvaliacao) {
            maiorAvaliacao = nota;
          }

          if (nota < menorAvaliacao) {
            menorAvaliacao = nota;
          }
        }

        printf("Média das notas: %.2f\n",
               somaDasAvaliacoes / quantidadeDeAvaliacoesDaCafeteria);
        printf("Votos por nota:\n");

        for (int nota = 1; nota <= 5; nota++) {
          printf("  Nota %d: %d voto(s)\n", nota, votosPorNota[nota - 1]);
        }

        printf("Maior nota: %d\n", maiorAvaliacao);
        printf("Menor nota: %d\n", menorAvaliacao);
      }

      do {
        printf("\nDigite 1 para voltar ao menu: ");
        scanf("%d", &continuar);
      } while (continuar != 1);

      break;
    case 7:
      printf("\nSaindo...\n");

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

  novo->nomeAvaliador = nomeAvaliador;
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
    free(lista);
    return novoInicio;
  }

  else{ListaCafeteria *atual = lista;

  for (int i = 0; i < posicao - 1 && atual != NULL; i++) {
    atual = atual->proximo;
  }

   if (atual == NULL || atual->proximo == NULL) {
    return lista;
  }

  ListaCafeteria *noParaDeletar = atual->proximo;
  atual->proximo = noParaDeletar->proximo;

  free(noParaDeletar);

  return lista;
}
  }

ListaCafeteria *atualizar(ListaCafeteria *lista, char *nomeAvaliador, int avaliacao, int posicao) {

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

  atual->nomeAvaliador = nomeAvaliador;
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

void mostrarListar(ListaCafeteria *lista){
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
void quantidadeDaLista(ListaCafeteria *lista) {

  int quantidade = 0;
  ListaCafeteria *atual = lista;

  while (atual != NULL) {
    quantidade++;
    atual = atual->proximo;
  }

  printf("\nQuantidade de avaliações cadastradas: %d\n", quantidade);
}

void liberarLista(ListaCafeteria *lista) {

  ListaCafeteria *atual = lista;

  while (atual != NULL) {

    ListaCafeteria *proximo = atual->proximo;

    free(atual);

    atual = proximo;
  }
}