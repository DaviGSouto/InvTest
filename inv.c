#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// --- DEFINICAO DA STRUCT ---
// Requisito: Criacao da struct Item com nome[30], tipo[20] e quantidade.
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// --- DEFINICOES GLOBAIS ---
#define MAX_ITENS 10 // Capacidade maxima da mochila

// Vetor de structs: Representa a mochila (inventario).
Item mochila[MAX_ITENS];
// Contador de itens: Acompanha o numero atual de itens na mochila.
int numItens = 0;

// --- FUNCOES DE UTILIDADE ---

/**
 * @brief Pausa a execucao do programa.
 */
void pausar() {
    printf("\nPressione ENTER para continuar....");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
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
 * @brief Exibe o cabecalho e o status atual da mochila.
 */
void exibirCabecalho() {
    limparTela();
    printf("===================================\n");
    printf("MOCHILA DE SOBREVIVENCIA - CODIGO DA ILHA\n");
    printf("===================================\n");
    printf("Items na Mochila: %d/%d\n\n", numItens, MAX_ITENS);
}

/**
 * @brief Implementa a busca sequencial por um item na mochila (funcao auxiliar).
 * @param nomeBusca O nome do item a ser procurado.
 * @return O indice do item encontrado ou -1 se nao for encontrado.
 */
int buscarItemPorNome(const char *nomeBusca) {
    for (int i = 0; i < numItens; i++) {
        // Compara os nomes ignorando case
        if (strcasecmp(mochila[i].nome, nomeBusca) == 0) {
            return i; // Item encontrado
        }
    }
    return -1; // Item nao encontrado
}

// --- FUNCOES OBRIGATORIAS ---

/**
 * @brief Funcao auxiliar para exibir a lista formatada de todos os itens.
 * @param titulo O titulo a ser exibido acima da lista.
 */
void listarItensAux(const char* titulo) {
    printf("\n--- %s (%d/%d) ---\n", titulo, numItens, MAX_ITENS);

    printf("-------------------------------------------------------------------------------------\n");
    printf("| %-30s | %-20s | %-10s |\n", "NOME", "TIPO", "QUANTIDADE");
    printf("-------------------------------------------------------------------------------------\n");

    if (numItens == 0) {
        printf("| %-65s |\n", "Mochila vazia. Nenhum item registrado.");
    } else {
        // Percorre o vetor de structs para listar os itens
        for (int i = 0; i < numItens; i++) {
            printf("| %-30s | %-20s | %-10d |\n",
                   mochila[i].nome,
                   mochila[i].tipo,
                   mochila[i].quantidade);
        }
    }
    printf("-------------------------------------------------------------------------------------\n");
}

/**
 * @brief Exibe a lista de itens e pausa a tela (Listar Itens).
 */
void listarItens() {
    listarItensAux("ITEMS NA MOCHILA");
    pausar();
}

/**
 * @brief Permite ao jogador cadastrar um novo item na mochila (Inserir Item).
 */
void inserirItem() {
    if (numItens >= MAX_ITENS) {
        printf("\nERRO: Mochila cheia! Nao eh possivel adicionar mais itens.\n");
        pausar();
        return;
    }

    Item novoItem;
    printf("\n--- Adicionar Novo Item ---\n");

    printf("\nNome do Item: ");
    // Limpa o buffer antes de ler a string.
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(novoItem.nome, sizeof(novoItem.nome), stdin) != NULL) {
        novoItem.nome[strcspn(novoItem.nome, "\n")] = 0;
    }

    printf("Tipo do Item (arma, municao, cura, etc.): ");
    scanf("%s", novoItem.tipo);

    printf("Quantidade: ");
    if (scanf("%d", &novoItem.quantidade) != 1 || novoItem.quantidade <= 0) {
        printf("\nERRO: Quantidade invalida. O item nao foi adicionado.\n");
        while ((c = getchar()) != '\n' && c != EOF);
        pausar();
        return;
    }

    mochila[numItens] = novoItem;
    numItens++;

    printf("\nItem '%s' adicionado com sucesso!\n", novoItem.nome);
    listarItensAux("ITEMS NA MOCHILA");
    pausar();
}

/**
 * @brief Permite ao jogador remover um item da mochila pelo nome (Remover Item).
 */
void removerItem() {
    if (numItens == 0) {
        printf("\nERRO: Mochila vazia. Nada para remover.\n");
        pausar();
        return;
    }

    char nomeBusca[30];
    printf("\n--- Remover Item ---\n");
    printf("Digite o nome do Item a ser removido: ");
    // Limpa o buffer de entrada
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, sizeof(nomeBusca), stdin) != NULL) {
        // Remove o newline '\n'
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }

    int indice = buscarItemPorNome(nomeBusca);

    if (indice != -1) {
        // Item encontrado. Remove o item deslocando os subsequentes.
        for (int i = indice; i < numItens - 1; i++) {
            mochila[i] = mochila[i+1];
        }

        numItens--;

        printf("\nItem '%s' removido com sucesso!\n", nomeBusca);
    } else {
        printf("\nERRO: Item '%s' nao encontrado na mochila.\n", nomeBusca);
    }

    listarItensAux("ITEMS NA MOCHILA");
    pausar();
}

// --- FUNCAO PRINCIPAL ---

int main() {
    int opcao;

    do {
        // Exibe o menu principal
        exibirCabecalho();

        // Menu de Opcoes (BUSCA REMOVIDA)
        printf("1. Adicionar Item (Loot)\n");
        printf("2. Remover Item\n");
        printf("3. Listar Itens na Mochila\n");
        printf("0. Sair\n");
        printf("-----------------------------------------\n");
        printf("Escolha uma Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nOpcao invalida. Por favor, digite um numero.\n");
            // Limpa o buffer
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            opcao = -1;
            pausar();
            continue;
        }

        switch (opcao) {
            case 1:
                inserirItem();
                break;
            case 2:
                removerItem();
                break;
            case 3:
                listarItens();
                break;
            case 0:
                printf("\nSalvando inventario... Jogador desconectado. Ate a proxima!\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                pausar();
                break;
        }
    } while (opcao != 0);

    return 0;
}