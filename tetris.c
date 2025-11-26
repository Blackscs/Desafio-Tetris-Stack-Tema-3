#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5
#define NUM_TIPOS_PECAS 4

// Definição da estrutura para representar uma peça
typedef struct {
    char nome;
    int id;
} Peca;

// Definição da estrutura da fila circular
typedef struct {
    Peca pecas[TAMANHO_FILA];
    int frente;
    int tras;
    int tamanho;
    int contador_id; // Contador para gerar IDs únicos
} Fila;

// Protótipos das funções
void inicializarFila(Fila *fila);
int filaVazia(Fila *fila);
int filaCheia(Fila *fila);
void enqueue(Fila *fila, Peca peca);
Peca dequeue(Fila *fila);
Peca gerarPeca(Fila *fila);
void exibirFila(Fila *fila);
void mostrarMenu();

int main() {
    Fila fila;
    int opcao;
    
    // Inicializar random seed
    srand(time(NULL));
    
    // Inicializar a fila
    inicializarFila(&fila);
    
    printf("=== Tetris Stack - Simulador de Fila de Pecas ===\n\n");
    
    // Preencher a fila inicial com 5 peças
    for (int i = 0; i < TAMANHO_FILA; i++) {
        Peca novaPeca = gerarPeca(&fila);
        enqueue(&fila, novaPeca);
    }
    
    do {
        exibirFila(&fila);
        mostrarMenu();
        
        printf("\nDigite sua opcao: ");
        scanf("%d", &opcao);
        
        switch (opcao) {
            case 1: // Jogar peça (dequeue)
                if (!filaVazia(&fila)) {
                    Peca pecaRemovida = dequeue(&fila);
                    printf(">>> Pecas jogada: [%c %d]\n", pecaRemovida.nome, pecaRemovida.id);
                    
                    // Adicionar uma nova peça automaticamente
                    if (!filaCheia(&fila)) {
                        Peca novaPeca = gerarPeca(&fila);
                        enqueue(&fila, novaPeca);
                        printf(">>> Nova peca adicionada: [%c %d]\n", novaPeca.nome, novaPeca.id);
                    }
                } else {
                    printf(">>> Erro: Fila vazia! Nao ha pecas para jogar.\n");
                }
                break;
                
            case 2: // Inserir nova peça (enqueue)
                if (!filaCheia(&fila)) {
                    Peca novaPeca = gerarPeca(&fila);
                    enqueue(&fila, novaPeca);
                    printf(">>> Nova peca adicionada: [%c %d]\n", novaPeca.nome, novaPeca.id);
                } else {
                    printf(">>> Erro: Fila cheia! Nao e possivel adicionar mais pecas.\n");
                }
                break;
                
            case 0: // Sair
                printf(">>> Saindo do programa...\n");
                break;
                
            default:
                printf(">>> Opcao invalida! Tente novamente.\n");
                break;
        }
        
        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar(); // Limpar buffer
            getchar(); // Aguardar Enter
            printf("\n");
        }
        
    } while (opcao != 0);
    
    return 0;
}

// Inicializa a fila com valores padrão
void inicializarFila(Fila *fila) {
    fila->frente = 0;
    fila->tras = -1;
    fila->tamanho = 0;
    fila->contador_id = 0;
}

// Verifica se a fila está vazia
int filaVazia(Fila *fila) {
    return fila->tamanho == 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *fila) {
    return fila->tamanho == TAMANHO_FILA;
}

// Adiciona uma peça ao final da fila
void enqueue(Fila *fila, Peca peca) {
    if (!filaCheia(fila)) {
        fila->tras = (fila->tras + 1) % TAMANHO_FILA;
        fila->pecas[fila->tras] = peca;
        fila->tamanho++;
    }
}

// Remove e retorna a peça da frente da fila
Peca dequeue(Fila *fila) {
    Peca pecaVazia = {' ', -1}; // Peça vazia para retorno de erro
    
    if (!filaVazia(fila)) {
        Peca pecaRemovida = fila->pecas[fila->frente];
        fila->frente = (fila->frente + 1) % TAMANHO_FILA;
        fila->tamanho--;
        return pecaRemovida;
    }
    
    return pecaVazia;
}

// Gera uma peça aleatória com ID único
Peca gerarPeca(Fila *fila) {
    char tiposPecas[NUM_TIPOS_PECAS] = {'I', 'O', 'T', 'L'};
    Peca novaPeca;
    
    // Selecionar tipo aleatório
    int indiceTipo = rand() % NUM_TIPOS_PECAS;
    novaPeca.nome = tiposPecas[indiceTipo];
    
    // Atribuir ID único
    novaPeca.id = fila->contador_id;
    fila->contador_id++;
    
    return novaPeca;
}

// Exibe o estado atual da fila
void exibirFila(Fila *fila) {
    printf("=== FILA DE PECAS FUTURAS ===\n");
    
    if (filaVazia(fila)) {
        printf("Fila vazia!\n");
    } else {
        int indice = fila->frente;
        for (int i = 0; i < fila->tamanho; i++) {
            printf("[%c %d] ", fila->pecas[indice].nome, fila->pecas[indice].id);
            indice = (indice + 1) % TAMANHO_FILA;
        }
        printf("\n");
    }
    printf("=============================\n");
}

// Mostra o menu de opções
void mostrarMenu() {
    printf("\n--- OPCOES DISPONIVEIS ---\n");
    printf("1 - Jogar peca (dequeue)\n");
    printf("2 - Inserir nova peca (enqueue)\n");
    printf("0 - Sair\n");
    printf("---------------------------\n");
}