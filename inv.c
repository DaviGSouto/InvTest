#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h> // Necessaria para a funcao clock()

// --- DEFINICOES DE STRUCTS ---

/**
 * @brief Struct Componente: Armazena os dados de um componente da torre de fuga.
 * Requisito: char nome[30], char tipo[20], int prioridade.
 */
typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
    // Campo para manter a quantidade para aderencia ao desafio anterior, 
    // embora nao seja explicitamente usado nas novas operacoes.
    int quantidade; 
} Componente;

// --- CONFIGURACOES GLOBAIS ---
#define MAX_COMPONENTES 20 // Capacidade maxima de componentes (Requisito: ate 20)
#define MAX_NOME 30
#define MAX_TIPO 20

// --- VARIAVEIS GLOBAIS DE CONTROLE ---
Componente componentes[MAX_COMPONENTES];
int numComponentes = 0;
// 0: Nao Ordenado, 1: Ordenado por Nome, 2: Ordenado por Tipo, 3: Ordenado por Prioridade
int statusOrdenacao = 0; 

// --- VARIAVEIS GLOBAIS DE MEDICAO ---
long long comparacoesContador = 0;
double tempoExecucao = 0.0;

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
 * @brief Exibe o cabecalho e o status atual do sistema.
 */
void exibirCabecalho() {
    limparTela();
    printf("===================================\n");
    printf("PLANO DE FUGA - CODIGO DA ILHA (NIVEL MESTRE)\n");
    printf("===================================\n");
    
    // Converte o status da ordenacao para string para exibicao no menu.
    const char* statusStr;
    if (statusOrdenacao == 1) {
        statusStr = "ORDENADO POR NOME";
    } else if (statusOrdenacao == 2) {
        statusStr = "ORDENADO POR TIPO";
    } else if (statusOrdenacao == 3) {
        statusStr = "ORDENADO POR PRIORIDADE";
    } else {
        statusStr = "NAO ORDENADO";
    }
    
    printf("Items na Mochila: %d/%d\n", numComponentes, MAX_COMPONENTES);
    // Requisito: Status da Ordenacao por Nome
    printf("Status da Ordenacao por Nome: %s\n\n", (statusOrdenacao == 1) ? "ORDENADO" : "NAO ORDENADO"); 

    printf("1. Adicionar Componente\n");
    printf("2. Descartar Componente\n");
    printf("3. Listar Componentes (Inventario)\n");
    printf("4. Organizar Mochila (Ordenar Componentes)\n");
    printf("5. Busca Binaria por Componente-Chave (por nome)\n");
    printf("0. ATIVAR TORRE DE FUGA (Sair)\n");
    printf("-----------------------------------------\n");
    printf("Escolha uma Opcao: ");
}

/**
 * @brief Exibe todos os componentes em formato de tabela.
 */
void mostrarComponentes() {
    printf("\n--- COMPONENTES ATUAIS (%d/%d) ---\n", numComponentes, MAX_COMPONENTES);

    printf("------------------------------------------------------------------------------------------------\n");
    printf("| %-30s | %-20s | %-10s | %-12s |\n", "NOME", "TIPO", "QTD", "PRIORIDADE");
    printf("------------------------------------------------------------------------------------------------\n");

    if (numComponentes == 0) {
        printf("| %-80s |\n", "Nenhum componente na mochila.");
    } else {
        for (int i = 0; i < numComponentes; i++) {
            printf("| %-30s | %-20s | %-10d | %-12d |\n",
                   componentes[i].nome,
                   componentes[i].tipo,
                   componentes[i].quantidade,
                   componentes[i].prioridade);
        }
    }
    printf("------------------------------------------------------------------------------------------------\n");
}

/**
 * @brief Troca dois componentes no vetor (utilizado pelos algoritmos de ordenacao).
 */
void trocar(Componente *a, Componente *b) {
    Componente temp = *a;
    *a = *b;
    *b = temp;
}

// =========================================================================
//                             OPERACOES BASICAS
// =========================================================================

/**
 * @brief Cadastra um novo componente.
 */
void adicionarComponente() {
    if (numComponentes >= MAX_COMPONENTES) {
        printf("\nERRO: Limite de componentes (%d) atingido.\n", MAX_COMPONENTES);
        pausar();
        return;
    }

    Componente novoC;
    printf("\n--- Coletando Novo Componente ---\n");
    
    // Limpa o buffer de entrada
    int c;
    while ((c = getchar()) != '\n' && c != EOF); 

    printf("Nome: ");
    if (fgets(novoC.nome, MAX_NOME, stdin) != NULL) {
        novoC.nome[strcspn(novoC.nome, "\n")] = 0;
    }

    printf("Tipo (Estrutural, Eletronico, Energia, etc.): ");
    scanf("%s", novoC.tipo);

    printf("Quantidade: ");
    if (scanf("%d", &novoC.quantidade) != 1 || novoC.quantidade <= 0) {
        printf("\nERRO: Quantidade invalida. Componente nao adicionado.\n");
        pausar();
        return;
    }

    printf("Prioridade da Montagem (1-10): ");
    if (scanf("%d", &novoC.prioridade) != 1 || novoC.prioridade < 1 || novoC.prioridade > 10) {
        printf("\nERRO: Prioridade invalida (deve ser entre 1 e 10). Componente nao adicionado.\n");
        pausar();
        return;
    }

    componentes[numComponentes] = novoC;
    numComponentes++;
    // Se o vetor eh alterado, o status de ordenacao e resetado.
    statusOrdenacao = 0; 
    
    printf("\nComponente '%s' adicionado com sucesso!\n", novoC.nome);
    pausar();
}

/**
 * @brief Remove um componente pelo nome.
 */
void descartarComponente() {
    if (numComponentes == 0) {
        printf("\nERRO: Mochila vazia. Nada para descartar.\n");
        pausar();
        return;
    }

    char nomeBusca[MAX_NOME];
    printf("\n--- Descartar Componente ---\n");
    printf("Digite o nome do Componente a ser descartado: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, MAX_NOME, stdin) != NULL) {
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }

    int indice = -1;
    for (int i = 0; i < numComponentes; i++) {
        if (strcasecmp(componentes[i].nome, nomeBusca) == 0) {
            indice = i;
            break;
        }
    }

    if (indice != -1) {
        for (int i = indice; i < numComponentes - 1; i++) {
            componentes[i] = componentes[i+1];
        }
        numComponentes--;
        statusOrdenacao = 0; // Vetor alterado
        printf("\nComponente '%s' descartado com sucesso!\n", nomeBusca);
    } else {
        printf("\nERRO: Componente '%s' nao encontrado.\n", nomeBusca);
    }
    pausar();
}

// =========================================================================
//                             ALGORITMOS DE ORDENACAO
// =========================================================================

/**
 * @brief Bubble Sort: Ordena por Nome (String).
 * Requisito: Contar comparacoes e medir tempo.
 */
void bubbleSortNome(Componente arr[], int n) {
    comparacoesContador = 0;
    clock_t inicio = clock();

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            // Conta a comparacao (strcasecmp)
            comparacoesContador++;
            if (strcasecmp(arr[j].nome, arr[j+1].nome) > 0) {
                trocar(&arr[j], &arr[j+1]);
            }
        }
    }

    clock_t fim = clock();
    tempoExecucao = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    statusOrdenacao = 1;
}

/**
 * @brief Insertion Sort: Ordena por Tipo (String).
 * Requisito: Contar comparacoes e medir tempo.
 */
void insertionSortTipo(Componente arr[], int n) {
    comparacoesContador = 0;
    clock_t inicio = clock();

    for (int i = 1; i < n; i++) {
        Componente chave = arr[i];
        int j = i - 1;

        while (j >= 0) {
            // Conta a comparacao
            comparacoesContador++;
            if (strcasecmp(arr[j].tipo, chave.tipo) > 0) {
                arr[j+1] = arr[j];
                j = j - 1;
            } else {
                break;
            }
        }
        arr[j+1] = chave;
    }

    clock_t fim = clock();
    tempoExecucao = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    statusOrdenacao = 2;
}

/**
 * @brief Selection Sort: Ordena por Prioridade (Int). (Maior para Menor)
 * Requisito: Contar comparacoes e medir tempo.
 */
void selectionSortPrioridade(Componente arr[], int n) {
    comparacoesContador = 0;
    clock_t inicio = clock();

    for (int i = 0; i < n - 1; i++) {
        int max_idx = i;
        for (int j = i + 1; j < n; j++) {
            // Conta a comparacao
            comparacoesContador++;
            // Maior prioridade primeiro (ordem decrescente)
            if (arr[j].prioridade > arr[max_idx].prioridade) { 
                max_idx = j;
            }
        }
        trocar(&arr[max_idx], &arr[i]);
    }

    clock_t fim = clock();
    tempoExecucao = ((double)(fim - inicio)) / CLOCKS_PER_SEC;
    statusOrdenacao = 3;
}

/**
 * @brief Menu para o jogador escolher a estrategia de ordenacao.
 */
void menuOrdenacao() {
    if (numComponentes <= 1) {
        printf("\nAVISO: Necessario pelo menos 2 componentes para ordenar.\n");
        pausar();
        return;
    }
    
    int criterio;
    do {
        limparTela();
        mostrarComponentes();
        printf("\n--- Estrategias de Organizacao ---\n");
        printf("Como deseja organizar os componentes?\n");
        printf("1. Por Nome (Ordem Alfabetica) - Bubble Sort\n");
        printf("2. Por Tipo - Insertion Sort\n");
        printf("3. Por Prioridade de Montagem (Maior para Menor) - Selection Sort\n");
        printf("0. Cancelar\n");
        printf("Escolha o criterio: ");

        if (scanf("%d", &criterio) != 1) {
            printf("\nOpcao invalida. Digite um numero.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            criterio = -1;
            pausar();
            continue;
        }

        if (criterio == 1) {
            bubbleSortNome(componentes, numComponentes);
            printf("\n✅ Ordenacao por Nome (Bubble Sort) concluida.\n");
        } else if (criterio == 2) {
            insertionSortTipo(componentes, numComponentes);
            printf("\n✅ Ordenacao por Tipo (Insertion Sort) concluida.\n");
        } else if (criterio == 3) {
            selectionSortPrioridade(componentes, numComponentes);
            printf("\n✅ Ordenacao por Prioridade (Selection Sort) concluida.\n");
        } else if (criterio == 0) {
            return;
        } else {
            printf("\nOpcao invalida. Tente novamente.\n");
            pausar();
            continue;
        }

        // Requisito: Desempenho educacional
        printf("Comparaçoes realizadas: %lld\n", comparacoesContador);
        printf("Tempo de execucao: %.6f segundos\n", tempoExecucao);
        mostrarComponentes();
        pausar();
        break; 

    } while (criterio != 0);
}

// =========================================================================
//                             BUSCA BINARIA OTIMIZADA
// =========================================================================

/**
 * @brief Busca Binaria por Nome (String).
 * Requisito: Aplicavel apenas apos ordenacao por nome.
 */
void buscaBinariaPorNome() {
    if (statusOrdenacao != 1) {
        // Requisito: Proibir uso se nao estiver ordenado por NOME
        printf("\nALERTA: A busca binaria requer que a mochila esteja ordenada por NOME.\n");
        printf("Use a opcao 4 e escolha '1. Por Nome' para organizar a mochila primeiro.\n");
        pausar();
        return;
    }
    
    if (numComponentes == 0) {
        printf("\nERRO: Mochila vazia. Nada para buscar.\n");
        pausar();
        return;
    }

    char nomeBusca[MAX_NOME];
    printf("\n--- Busca Binaria por Componente-Chave ---\n");
    printf("Nome do componente a buscar: ");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);

    if (fgets(nomeBusca, MAX_NOME, stdin) != NULL) {
        nomeBusca[strcspn(nomeBusca, "\n")] = 0;
    }
    
    comparacoesContador = 0;
    clock_t inicio = clock();

    int inicioV = 0;
    int fimV = numComponentes - 1;
    int encontrado = 0;
    int meio = -1;

    // Implementacao da Busca Binaria
    while (inicioV <= fimV) {
        meio = (inicioV + fimV) / 2;
        int resultadoComparacao;

        comparacoesContador++; 
        resultadoComparacao = strcasecmp(componentes[meio].nome, nomeBusca);

        if (resultadoComparacao == 0) {
            encontrado = 1;
            break;
        } else if (resultadoComparacao < 0) {
            inicioV = meio + 1; 
        } else {
            fimV = meio - 1; 
        }
    }

    clock_t fim = clock();
    tempoExecucao = ((double)(fim - inicio)) / CLOCKS_PER_SEC;

    if (encontrado) {
        // Requisito: Montagem final (confirmar visualmente a presenca)
        printf("\n--- Componente-Chave Encontrado! ---\n");
        printf("Nome: %s, Tipo: %s, Qtd: %d, Prio: %d\n", 
               componentes[meio].nome, componentes[meio].tipo, 
               componentes[meio].quantidade, componentes[meio].prioridade);
        printf("------------------------------------\n");
    } else {
        printf("\n❌ Componente-Chave '%s' nao encontrado.\n", nomeBusca);
    }
    
    // Requisito: Medicao de desempenho
    printf("Comparaçoes realizadas: %lld\n", comparacoesContador);
    printf("Tempo de execucao: %.6f segundos\n", tempoExecucao);
    pausar();
}

// =========================================================================
//                             FUNCAO PRINCIPAL (FLUXO)
// =========================================================================

int main() {
    int opcao;

    do {
        // Exibe o menu interativo (Requisito: Interface amigavel)
        exibirCabecalho();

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
                adicionarComponente();
                break;
            case 2:
                descartarComponente();
                break;
            case 3:
                mostrarComponentes();
                pausar();
                break;
            case 4:
                menuOrdenacao();
                break;
            case 5:
                buscaBinariaPorNome();
                break;
            case 0:
                printf("\n===================================\n");
                printf("!!! TORRE DE FUGA ATIVADA !!!\n");
                printf("Componentes Finais:\n");
                mostrarComponentes();
                printf("Boa sorte, Mestre de Sobrevivencia!\n");
                printf("===================================\n");
                break;
            default:
                printf("\nOpcao invalida. Tente novamente.\n");
                pausar();
                break;
        }
    } while (opcao != 0);

    return 0;
}