#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- DEFINICOES DE STRUCTS ---

/**
 * @brief Struct Item: Armazena os dados de um item na mochila.
 * Requisito: char nome[30], char tipo[20], int quantidade.
 */
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

/**
 * @brief Struct No: Representa um no na lista encadeada.
 * Requisito: Item dados e struct No* proximo.
 */
typedef struct No {
    Item dados;
    struct No* proximo;
} No;

// --- CONFIGURACOES GLOBAIS ---
#define MAX_ITENS 10 // Capacidade maxima do vetor (lista sequencial)

// --- VARIAVEIS GLOBAIS PARA VETOR ---
Item mochilaVetor[MAX_ITENS];
int numItensVetor = 0;
int comparacoesBusca = 0; // Contador de comparacoes para Busca Sequencial e Binaria

// --- VARIAVEIS GLOBAIS PARA LISTA ENACADEADA ---
No* mochilaLista = NULL; // Ponteiro para o inicio da lista
int numItensLista = 0;


// =========================================================================
//                             FUNCOES DE UTILIDADE
// =========================================================================

/**
 * @brief Pausa a execucao do programa ate que o usuario pressione ENTER.
 */
void pausar() {
    printf("\nPressione ENTER para continuar....");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Limpa o buffer de entrada
    getchar(); // Espera pelo ENTER
}

/**
 * @brief Limpa a tela do terminal.
 */
void limparTela() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

/**
 * @brief Exibe os dados de um item encontrado.
 * @param item O item a ser exibido.
 */
void exibirItemEncontrado(Item item) {
    printf("\n--- Item Encontrado! ---\n");
    printf("Nome: %s\n", item.nome);
    printf("Tipo: %s\n", item.tipo);
    printf("Quantidade: %d\n", item.quantidade);
    printf("----------------------------\n");
}

// =========================================================================
//                      OPERACOES NA MOCHILA (VETOR)
// =========================================================================

/**
 * @brief Funcao auxiliar para exibir a lista formatada de itens no vetor.
 */
void listarItensVetorAux(const char* titulo) {
    printf("\n--- %s (VETOR - %d/%d) ---\n", titulo, numItensVetor, MAX_ITENS);

    printf("-------------------------------------------------------------------------------------\n");
    printf("| %-30s | %-20s | %-10s |\n", "NOME", "TIPO", "QUANTIDADE");
    printf("-------------------------------------------------------------------------------------\n");

    if (numItensVetor == 0) {
        printf("| %-65s |\n", "Mochila vazia. Nenhum item registrado.");
    } else {
        for (int i = 0; i < numItensVetor; i++) {
            printf("| %-30s | %-20s | %-10d |\n",
                   mochilaVetor[i].nome,
                   mochilaVetor[i].tipo,
                   mochilaVetor[i].quantidade);
        }
    }
    printf("-------------------------------------------------------------------------------------\n");
}

/**
 * @brief Insere um novo item no vetor.
 */
void inserirItemVetor() {
    if (numItensVetor >= MAX_ITENS) {
        printf("\nERRO: Mochila (VETOR) cheia! Capacidade maxima atingida.\n");
        pausar();
        return;
    }

    Item novoItem;
    printf("\n--- Adicionar Novo Item (VETOR) ---\n");

    printf("\nNome do Item: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Limpa o buffer

    if (fgets(novoItem.nome, sizeof(novoItem.nome), stdin) != NULL) {
        novoItem.nome[strcspn(novoItem.nome, "\n")] = 0;
    }

    printf("Tipo do Item (arma, municao, cura, etc.): ");
    scanf("%s", novoItem.tipo);

    printf("Quantidade: ");
    if (scanf("%d", &novoItem.quantidade) != 1 || novoItem.quantidade <= 0) {
        printf("\nERRO: Quantidade invalida. Item nao adicionado.\n");
        while ((c = getchar()) != '\n' && c != EOF);
        pausar();
        return;
    }

    // Insercao no final do vetor
    mochilaVetor[numItensVetor] = novoItem;
    numItensVetor++;

    printf("\nItem '%s' adicionado com sucesso na mochila (VETOR)!\n", novoItem.nome);
    listarItensVetorAux("ITENS NA MOCHILA");
    pausar();
}

/**
 * @brief Remove um item do vetor pelo nome.
 */
void removerItemVetor() {
    if (numItensVetor == 0) {
        printf("\nERRO: Mochila (VETOR) vazia. Nada para remover.\n");
        pausar();
        return;
    }

    char nomeBusca[30];
    printf("\n--- Remover Item (VETOR) ---\n");
    printf("Digite o nome do Item a ser removido: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, sizeof(nomeBusca), stdin) != NULL) {
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }

    int indice = -1;
    for (int i = 0; i < numItensVetor; i++) {
        if (strcasecmp(mochilaVetor[i].nome, nomeBusca) == 0) {
            indice = i;
            break;
        }
    }

    if (indice != -1) {
        for (int i = indice; i < numItensVetor - 1; i++) {
            mochilaVetor[i] = mochilaVetor[i+1];
        }
        numItensVetor--;
        printf("\nItem '%s' removido com sucesso da mochila (VETOR)!\n", nomeBusca);
    } else {
        printf("\nERRO: Item '%s' nao encontrado na mochila (VETOR).\n", nomeBusca);
    }

    listarItensVetorAux("ITENS NA MOCHILA");
    pausar();
}

/**
 * @brief Lista todos os itens do vetor.
 */
void listarItensVetor() {
    listarItensVetorAux("ITENS NA MOCHILA");
    pausar();
}

/**
 * @brief Ordena o vetor pelo nome do item (Bubble Sort).
 * Requisito: Ordenacao no vetor (Bubble Sort ou Selection Sort).
 */
void ordenarVetor() {
    if (numItensVetor <= 1) {
        printf("\nAVISO: O vetor tem 0 ou 1 item. Nao ha necessidade de ordenacao.\n");
        pausar();
        return;
    }

    // Implementacao do Bubble Sort
    for (int i = 0; i < numItensVetor - 1; i++) {
        for (int j = 0; j < numItensVetor - 1 - i; j++) {
            if (strcasecmp(mochilaVetor[j].nome, mochilaVetor[j+1].nome) > 0) {
                Item temp = mochilaVetor[j];
                mochilaVetor[j] = mochilaVetor[j+1];
                mochilaVetor[j+1] = temp;
            }
        }
    }

    printf("\n✅ Mochila (VETOR) ordenada com sucesso pelo nome do item (Bubble Sort).\n");
    listarItensVetorAux("ITENS NA MOCHILA (ORDENADA)");
    pausar();
}

/**
 * @brief Realiza a busca sequencial no vetor.
 * @return 1 se encontrado, 0 se nao.
 */
int buscarSequencialVetor() {
    if (numItensVetor == 0) {
        printf("\nERRO: Mochila (VETOR) vazia. Nada para buscar.\n");
        pausar();
        return 0;
    }

    char nomeBusca[30];
    printf("\n--- Buscar Item (BUSCA SEQUENCIAL / VETOR) ---\n");
    printf("Digite o nome do Item que deseja buscar: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, sizeof(nomeBusca), stdin) != NULL) {
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }

    comparacoesBusca = 0; // Reseta o contador

    int indice = -1;
    for (int i = 0; i < numItensVetor; i++) {
        comparacoesBusca++;
        if (strcasecmp(mochilaVetor[i].nome, nomeBusca) == 0) {
            indice = i;
            break;
        }
    }

    if (indice != -1) {
        exibirItemEncontrado(mochilaVetor[indice]);
        printf("Comparacoes realizadas: %d\n", comparacoesBusca); // Requisito: Contador
        return 1;
    } else {
        printf("\n❌ Item '%s' nao encontrado na mochila (VETOR).\n", nomeBusca);
        printf("Comparacoes realizadas: %d\n", comparacoesBusca);
        return 0;
    }
}

/**
 * @brief Realiza a busca binaria no vetor (requer ordenacao).
 * @return 1 se encontrado, 0 se nao.
 * Requisito: Busca binaria (apenas no vetor).
 */
int buscarBinariaVetor() {
    if (numItensVetor == 0) {
        printf("\nERRO: Mochila (VETOR) vazia. Nada para buscar.\n");
        pausar();
        return 0;
    }

    printf("\n--- Buscar Item (BUSCA BINARIA / VETOR) ---\n");

    // Verifica se o vetor esta ordenado (nao estritamente necessario, mas bom para usabilidade)
    // O usuario deve ser instruido a ordenar primeiro (opcao 4)
    printf("AVISO: A Busca Binaria funciona APENAS em vetores ORDENADOS.\n");

    char nomeBusca[30];
    printf("Digite o nome do Item que deseja buscar: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, sizeof(nomeBusca), stdin) != NULL) {
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }

    comparacoesBusca = 0; // Reseta o contador

    int inicio = 0;
    int fim = numItensVetor - 1;
    int encontrado = 0;

    // Implementacao da Busca Binaria
    while (inicio <= fim) {
        int meio = (inicio + fim) / 2;
        int resultadoComparacao;

        comparacoesBusca++; // Conta a comparacao principal
        resultadoComparacao = strcasecmp(mochilaVetor[meio].nome, nomeBusca);

        if (resultadoComparacao == 0) {
            exibirItemEncontrado(mochilaVetor[meio]);
            encontrado = 1;
            break;
        } else if (resultadoComparacao < 0) {
            inicio = meio + 1; // Item esta na metade direita
        } else {
            fim = meio - 1; // Item esta na metade esquerda
        }
    }

    if (encontrado) {
        printf("Comparacoes realizadas: %d\n", comparacoesBusca); // Requisito: Contador
        return 1;
    } else {
        printf("\n❌ Item '%s' nao encontrado na mochila (VETOR).\n", nomeBusca);
        printf("Comparacoes realizadas: %d\n", comparacoesBusca);
        return 0;
    }
}

// =========================================================================
//                   OPERACOES NA MOCHILA (LISTA ENCADEDA)
// =========================================================================

/**
 * @brief Funcao auxiliar para exibir a lista formatada de itens na lista.
 */
void listarItensListaAux(const char* titulo) {
    printf("\n--- %s (LISTA ENCADEDA - %d itens) ---\n", titulo, numItensLista);

    printf("-------------------------------------------------------------------------------------\n");
    printf("| %-30s | %-20s | %-10s |\n", "NOME", "TIPO", "QUANTIDADE");
    printf("-------------------------------------------------------------------------------------\n");

    if (mochilaLista == NULL) {
        printf("| %-65s |\n", "Mochila vazia. Nenhum item registrado.");
    } else {
        No* atual = mochilaLista;
        while (atual != NULL) {
            printf("| %-30s | %-20s | %-10d |\n",
                   atual->dados.nome,
                   atual->dados.tipo,
                   atual->dados.quantidade);
            atual = atual->proximo;
        }
    }
    printf("-------------------------------------------------------------------------------------\n");
}

/**
 * @brief Insere um novo item na lista encadeada (insercao no inicio).
 */
void inserirItemLista() {
    Item novoItem;
    printf("\n--- Adicionar Novo Item (LISTA) ---\n");

    printf("\nNome do Item: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // Limpa o buffer

    if (fgets(novoItem.nome, sizeof(novoItem.nome), stdin) != NULL) {
        novoItem.nome[strcspn(novoItem.nome, "\n")] = 0;
    }

    printf("Tipo do Item (arma, municao, cura, etc.): ");
    scanf("%s", novoItem.tipo);

    printf("Quantidade: ");
    if (scanf("%d", &novoItem.quantidade) != 1 || novoItem.quantidade <= 0) {
        printf("\nERRO: Quantidade invalida. Item nao adicionado.\n");
        while ((c = getchar()) != '\n' && c != EOF);
        pausar();
        return;
    }

    // Aloca um novo no
    No* novoNo = (No*)malloc(sizeof(No));
    if (novoNo == NULL) {
        printf("\nERRO: Falha na alocacao de memoria.\n");
        pausar();
        return;
    }

    // Preenche o no
    novoNo->dados = novoItem;
    novoNo->proximo = mochilaLista;

    // Atualiza o cabecalho da lista
    mochilaLista = novoNo;
    numItensLista++;

    printf("\nItem '%s' adicionado com sucesso na mochila (LISTA ENCADEDA)!\n", novoItem.nome);
    listarItensListaAux("ITENS NA MOCHILA");
    pausar();
}

/**
 * @brief Remove um item da lista encadeada pelo nome.
 */
void removerItemLista() {
    if (mochilaLista == NULL) {
        printf("\nERRO: Mochila (LISTA) vazia. Nada para remover.\n");
        pausar();
        return;
    }

    char nomeBusca[30];
    printf("\n--- Remover Item (LISTA ENCADEDA) ---\n");
    printf("Digite o nome do Item a ser removido: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, sizeof(nomeBusca), stdin) != NULL) {
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }

    No* atual = mochilaLista;
    No* anterior = NULL;
    int encontrado = 0;

    // Busca o no a ser removido
    while (atual != NULL) {
        if (strcasecmp(atual->dados.nome, nomeBusca) == 0) {
            encontrado = 1;
            break;
        }
        anterior = atual;
        atual = atual->proximo;
    }

    if (encontrado) {
        if (anterior == NULL) {
            // O item a ser removido eh o primeiro
            mochilaLista = atual->proximo;
        } else {
            // O item a ser removido nao eh o primeiro
            anterior->proximo = atual->proximo;
        }
        free(atual); // Libera a memoria
        numItensLista--;
        printf("\nItem '%s' removido com sucesso da mochila (LISTA ENCADEDA)!\n", nomeBusca);
    } else {
        printf("\nERRO: Item '%s' nao encontrado na mochila (LISTA ENCADEDA).\n", nomeBusca);
    }

    listarItensListaAux("ITENS NA MOCHILA");
    pausar();
}

/**
 * @brief Lista todos os itens da lista encadeada.
 */
void listarItensLista() {
    listarItensListaAux("ITENS NA MOCHILA");
    pausar();
}

/**
 * @brief Realiza a busca sequencial na lista encadeada.
 * @return 1 se encontrado, 0 se nao.
 */
int buscarSequencialLista() {
    if (mochilaLista == NULL) {
        printf("\nERRO: Mochila (LISTA) vazia. Nada para buscar.\n");
        pausar();
        return 0;
    }

    char nomeBusca[30];
    printf("\n--- Buscar Item (BUSCA SEQUENCIAL / LISTA ENCADEDA) ---\n");
    printf("Digite o nome do Item que deseja buscar: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, sizeof(nomeBusca), stdin) != NULL) {
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }

    comparacoesBusca = 0; // Reseta o contador
    No* atual = mochilaLista;
    int encontrado = 0;

    // Implementacao da Busca Sequencial
    while (atual != NULL) {
        comparacoesBusca++;
        if (strcasecmp(atual->dados.nome, nomeBusca) == 0) {
            exibirItemEncontrado(atual->dados);
            encontrado = 1;
            break;
        }
        atual = atual->proximo;
    }

    if (encontrado) {
        printf("Comparacoes realizadas: %d\n", comparacoesBusca); // Requisito: Contador
        return 1;
    } else {
        printf("\n❌ Item '%s' nao encontrado na mochila (LISTA ENCADEDA).\n", nomeBusca);
        printf("Comparacoes realizadas: %d\n", comparacoesBusca);
        return 0;
    }
}

// =========================================================================
//                                   MENUS
// =========================================================================

/**
 * @brief Menu de operacoes para a estrutura de VETOR.
 */
void menuVetor() {
    int opcao;
    do {
        limparTela();
        printf("===================================\n");
        printf("MOCHILA (VETOR / LISTA SEQUENCIAL)\n");
        printf("===================================\n");
        printf("Items: %d/%d\n\n", numItensVetor, MAX_ITENS);
        
        printf("1. Inserir Novo Item\n");
        printf("2. Remover Item\n");
        printf("3. Listar Itens\n");
        printf("-----------------------------------------\n");
        printf("4. Ordenar Itens (Bubble Sort)\n");
        printf("5. Buscar Item (Busca Sequencial)\n");
        printf("6. Buscar Item (Busca Binaria)\n");
        printf("-----------------------------------------\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nOpcao invalida. Digite um numero.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            opcao = -1;
            pausar();
            continue;
        }

        switch (opcao) {
            case 1: inserirItemVetor(); break;
            case 2: removerItemVetor(); break;
            case 3: listarItensVetor(); break;
            case 4: ordenarVetor(); break;
            case 5: buscarSequencialVetor(); pausar(); break;
            case 6: buscarBinariaVetor(); pausar(); break;
            case 0: break;
            default: printf("\nOpcao invalida. Tente novamente.\n"); pausar(); break;
        }
    } while (opcao != 0);
}

/**
 * @brief Menu de operacoes para a estrutura de LISTA ENCADEDA.
 */
void menuLista() {
    int opcao;
    do {
        limparTela();
        printf("===================================\n");
        printf("MOCHILA (LISTA ENCADEDA / DINAMICA)\n");
        printf("===================================\n");
        printf("Items: %d\n\n", numItensLista);

        printf("1. Inserir Novo Item\n");
        printf("2. Remover Item\n");
        printf("3. Listar Itens\n");
        printf("-----------------------------------------\n");
        printf("4. Buscar Item (Busca Sequencial)\n"); // Busca Sequencial eh a unica busca viavel em lista encadeada nao ordenada
        printf("-----------------------------------------\n");
        printf("0. Voltar ao Menu Principal\n");
        printf("Escolha uma Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nOpcao invalida. Digite um numero.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            opcao = -1;
            pausar();
            continue;
        }

        switch (opcao) {
            case 1: inserirItemLista(); break;
            case 2: removerItemLista(); break;
            case 3: listarItensLista(); break;
            case 4: buscarSequencialLista(); pausar(); break;
            case 0: break;
            default: printf("\nOpcao invalida. Tente novamente.\n"); pausar(); break;
        }
    } while (opcao != 0);
}

// =========================================================================
//                             FUNCAO PRINCIPAL
// =========================================================================

int main() {
    int opcao;

    do {
        limparTela();
        printf("===================================\n");
        printf("SELETOR DE ESTRUTURA DE INVENTARIO\n");
        printf("===================================\n");
        printf("Escolha a estrutura de dados para o inventario:\n\n");

        printf("1. Mochila com VETOR (Lista Sequencial)\n");
        printf("2. Mochila com LISTA ENCADEDA (Estrutura Dinamica)\n");
        printf("0. Sair do Jogo\n");
        printf("-----------------------------------------\n");
        printf("Escolha uma Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nOpcao invalida. Digite um numero.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            opcao = -1;
            pausar();
            continue;
        }

        switch (opcao) {
            case 1:
                menuVetor();
                break;
            case 2:
                menuLista();
                break;
            case 0:
                printf("\nDesconectando do servidor... Inventario salvo.\n");
                // Libera a memoria alocada pela lista encadeada antes de sair
                No* atual = mochilaLista;
                No* proximo;
                while (atual != NULL) {
                    proximo = atual->proximo;
                    free(atual);
                    atual = proximo;
                }
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                pausar();
                break;
        }
    } while (opcao != 0);

    return 0;
}