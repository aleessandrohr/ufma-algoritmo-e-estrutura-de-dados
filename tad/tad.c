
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

ListaCafeteria *deletar(ListaCafeteria *lista, int posicao, bool *removeu);

ListaCafeteria *atualizar(ListaCafeteria *lista, char *nomeAvaliador,
                          int avaliacao, int posicao, bool *atualizou);

void buscarPorNome(ListaCafeteria *lista, char *nome);

void mostrarListar(ListaCafeteria *lista);

int quantidadeDaLista(ListaCafeteria *lista);

void liberarLista(ListaCafeteria *lista);

void pausar(void);

bool limparEntrada(void);

int main(void) {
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

    if (scanf("%d", &opcao) != 1) {
      if (!limparEntrada()) {
        liberarLista(listaDeAvaliacoes);
        return 0;
      }

      printf("\nEntrada inválida. Digite um número.\n");

      continue;
    }

    switch (opcao) {
    case 1: {
      char nomeAvaliador[100];

      printf("\nDigite o nome do avaliador: ");

      if (scanf(" %99[^\n]", nomeAvaliador) != 1) {
        if (!limparEntrada()) {
          liberarLista(listaDeAvaliacoes);
          return 0;
        }

        printf("\nNão foi possível ler o nome.\n");
        pausar();
        break;
      }

      int avaliacao;
      bool avaliacaoValida;

      do {
        printf("\nQual é a avaliação para a cafeteria (de 1 a 5)? ");

        if (scanf("%d", &avaliacao) != 1) {
          if (!limparEntrada()) {
            liberarLista(listaDeAvaliacoes);
            return 0;
          }

          printf("\nEntrada inválida. Digite um número.\n");
          avaliacaoValida = false;
          continue;
        }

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
      char nomeBuscado[100];

      printf("\nDigite o nome do avaliador que deseja buscar: ");

      if (scanf(" %99[^\n]", nomeBuscado) != 1) {
        if (!limparEntrada()) {
          liberarLista(listaDeAvaliacoes);
          return 0;
        }

        printf("\nNão foi possível ler o nome.\n");
        pausar();
        break;
      }

      buscarPorNome(listaDeAvaliacoes, nomeBuscado);

      pausar();

      break;
    }

    case 4: {
      if (listaDeAvaliacoes == NULL) {
        printf("\nAinda não há avaliações cadastradas.\n");
      } else {
        printf("\nQual avaliação você gostaria de modificar?\n");

        // Mostra as avaliações e suas posições.
        mostrarListar(listaDeAvaliacoes);

        int valorPosicaoModificado;
        bool posicaoValida;

        // Solicita e valida a posição.
        do {
          printf("\nDigite a posição da avaliação que deseja modificar: ");

          if (scanf("%d", &valorPosicaoModificado) != 1) {
            if (!limparEntrada()) {
              liberarLista(listaDeAvaliacoes);
              return 0;
            }

            printf("\nEntrada inválida. Digite um número.\n");
            posicaoValida = false;
            continue;
          }

          posicaoValida =
              valorPosicaoModificado >= 0 &&
              valorPosicaoModificado < quantidadeDaLista(listaDeAvaliacoes);

          if (!posicaoValida) {
            printf("\nPosição inválida. Digite uma posição listada acima.\n");
          }

        } while (!posicaoValida);

        // Solicita o novo nome.
        char novoNome[100];

        printf("\nDigite o novo nome do avaliador: ");

        if (scanf(" %99[^\n]", novoNome) != 1) {
          if (!limparEntrada()) {
            liberarLista(listaDeAvaliacoes);
            return 0;
          }

          printf("\nNão foi possível ler o nome.\n");
          pausar();
          break;
        }

        // Solicita e valida a nova avaliação.
        int novaAvaliacao;
        bool novaAvaliacaoValida;

        do {
          printf("\nDigite a nova avaliação (de 1 a 5): ");

          if (scanf("%d", &novaAvaliacao) != 1) {
            if (!limparEntrada()) {
              liberarLista(listaDeAvaliacoes);
              return 0;
            }

            printf("\nEntrada inválida. Digite um número.\n");
            novaAvaliacaoValida = false;
            continue;
          }

          novaAvaliacaoValida =
              novaAvaliacao >= 1 && novaAvaliacao <= 5;

          if (!novaAvaliacaoValida) {
            printf("\nA avaliação deve ser um número de 1 a 5.\n");
            printf("Tente novamente.\n");
          }

        } while (!novaAvaliacaoValida);

        // Realiza a atualização na lista.
        bool atualizou = false;

        listaDeAvaliacoes = atualizar(
            listaDeAvaliacoes,
            novoNome,
            novaAvaliacao,
            valorPosicaoModificado,
            &atualizou
        );

        if (atualizou) {
          printf("\nAvaliação atualizada com sucesso!\n");
        } else {
          printf("\nNão foi possível atualizar a avaliação.\n");
        }
      }

      pausar();

      break;
    }

    case 5: {
      if (listaDeAvaliacoes == NULL) {
        printf("\nAinda não há avaliações cadastradas.\n");
      } else {
        printf("\nQual avaliação você gostaria de remover?\n");

        mostrarListar(listaDeAvaliacoes);

        int posicaoRemover;
        bool posicaoValida;

        do {
          printf("\nDigite a posição da avaliação que deseja remover: ");

          if (scanf("%d", &posicaoRemover) != 1) {
            if (!limparEntrada()) {
              liberarLista(listaDeAvaliacoes);
              return 0;
            }

            printf("\nEntrada inválida. Digite um número.\n");
            posicaoValida = false;
            continue;
          }

          posicaoValida =
              posicaoRemover >= 0 &&
              posicaoRemover < quantidadeDaLista(listaDeAvaliacoes);

          if (!posicaoValida) {
            printf("\nPosição inválida. Digite uma posição listada acima.\n");
          }

        } while (!posicaoValida);

        int confirmacao;
        bool confirmacaoValida;

        do {
          printf("\nDigite 1 para confirmar ou 2 para cancelar a remoção: ");

          if (scanf("%d", &confirmacao) != 1) {
            if (!limparEntrada()) {
              liberarLista(listaDeAvaliacoes);
              return 0;
            }

            printf("\nEntrada inválida. Digite 1 ou 2.\n");
            confirmacaoValida = false;
            continue;
          }

          confirmacaoValida = confirmacao == 1 || confirmacao == 2;

          if (!confirmacaoValida) {
            printf("\nOpção inválida. Digite 1 ou 2.\n");
          }

        } while (!confirmacaoValida);

        if (confirmacao == 1) {
          bool removeu = false;

          listaDeAvaliacoes =
              deletar(listaDeAvaliacoes, posicaoRemover, &removeu);

          if (removeu) {
            printf("\nAvaliação removida com sucesso!\n");

            printf("\nAvaliações restantes:\n");
            mostrarListar(listaDeAvaliacoes);
          } else {
            printf("\nNão foi possível remover a avaliação.\n");
          }

        } else {
          printf("\nOperação cancelada.\n");
        }
      }

      pausar();

      break;
    }

    case 6: {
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
    }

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

ListaCafeteria *deletar(ListaCafeteria *lista, int posicao, bool *removeu) {
  if (removeu != NULL) {
    *removeu = false;
  }

  if (lista == NULL || posicao < 0) {
    return lista;
  }

  if (posicao == 0) {
    ListaCafeteria *novoInicio = lista->proximo;

    free(lista->nomeAvaliador);
    free(lista);

    if (removeu != NULL) {
      *removeu = true;
    }

    return novoInicio;
  }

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

  if (removeu != NULL) {
    *removeu = true;
  }

  return lista;
}

ListaCafeteria *atualizar(ListaCafeteria *lista, char *nomeAvaliador,
                          int avaliacao, int posicao, bool *atualizou) {

  if (atualizou != NULL) {
    *atualizou = false;
  }

  if (lista == NULL || posicao < 0 || nomeAvaliador == NULL ||
      nomeAvaliador[0] == '\0' || avaliacao < 1 || avaliacao > 5) {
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

  if (atualizou != NULL) {
    *atualizou = true;
  }

  return lista;
}

void buscarPorNome(ListaCafeteria *lista, char *nome) {
  if (nome == NULL || nome[0] == '\0') {
    printf("\nNome inválido para pesquisa.\n");
    return;
  }

  if (lista == NULL) {
    printf("\nAinda não há avaliações cadastradas.\n");
    return;
  }

  ListaCafeteria *atual = lista;
  int encontrado = 0;

  for (int posicao = 0; atual != NULL; posicao++) {
    if (strcmp(atual->nomeAvaliador, nome) == 0) {
      printf("\nAvaliação encontrada na posição %d:\n", posicao);
      printf("Nome: %s\n", atual->nomeAvaliador);
      printf("Avaliação: %d\n", atual->avaliacao);

      encontrado++;
    }

    atual = atual->proximo;
  }

  if (encontrado == 0) {
    printf("\nAvaliador com nome '%s' não encontrado na lista.\n", nome);
  } else {
    printf("\nTotal de avaliações encontradas: %d\n", encontrado);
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

bool limparEntrada(void) {
  int c;

  while ((c = getchar()) != '\n' && c != EOF) {
  }

  return c != EOF;
}
