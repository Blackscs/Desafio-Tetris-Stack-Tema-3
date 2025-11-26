#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAMANHO_FILA 5
#define TAMANHO_PILHA 3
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
} Fila;

// Definição da estrutura da pilha
typedef struct {
    Peca pecas[TAMANHO_PILHA];
    int topo;
    int tamanho;
} Pilha;

// Protótipos das funções
void inicializarFila(Fila *fila);
void inicializarPilha(Pilha *pilha);
int filaVazia(Fila *fila);
int filaCheia(Fila *fila);
int pilhaVazia(Pilha *pilha);
int pilhaCheia(Pilha *pilha);
void enqueue(Fila *fila, Peca peca);
Peca dequeue(Fila *fila);
void push(Pilha *pilha, Peca peca);
Peca pop(Pilha *pilha);
Peca gerarPeca(int *contador_id);
void exibirEstado(Fila *fila, Pilha *pilha);
void mostrarMenu();

int main() {
    Fila fila;
    Pilha pilha;
    int opcao;
    int contador_id = 0;
    
    // Inicializar random seed
    srand(time(NULL));
    
    // Inicializar estruturas
    inicializarFila(&fila);
    inicializarPilha(&pilha);
    
    printf("=== Tetris Stack - Gerenciador de Pecas ===\n\n");
    
    // Preencher a fila inicial com 5 peças
    for (int i = 0; i < TAMANHO_FILA; i++) {
        Peca novaPeca = gerarPeca(&contador_id);
        enqueue(&fila, novaPeca);
    }
    
    do {
        exibirEstado(&fila, &pilha);
        mostrarMenu();
        
        printf("\nDigite sua opcao: ");
        scanf("%d", &opcao);
        
        switch (opcao) {
            case 1: // Jogar peça (dequeue da fila)
                if (!filaVazia(&fila)) {
                    Peca pecaRemovida = dequeue(&fila);
                    printf(">>> Peca jogada: [%c %d]\n", pecaRemovida.nome, pecaRemovida.id);
                    
                    // Adicionar uma nova peça automaticamente para manter fila cheia
                    Peca novaPeca = gerarPeca(&contador_id);
                    enqueue(&fila, novaPeca);
                    printf(">>> Nova peca adicionada a fila: [%c %d]\n", novaPeca.nome, novaPeca.id);
                } else {
                    printf(">>> Erro: Fila vazia! Nao ha pecas para jogar.\n");
                }
                break;
                
            case 2: // Reservar peça (mover da fila para pilha)
                if (!filaVazia(&fila)) {
                    if (!pilhaCheia(&pilha)) {
                        Peca pecaReservada = dequeue(&fila);
                        push(&pilha, pecaReservada);
                        printf(">>> Peca reservada: [%c %d]\n", pecaReservada.nome, pecaReservada.id);
                        
                        // Adicionar uma nova peça automaticamente para manter fila cheia
                        Peca novaPeca = gerarPeca(&contador_id);
                        enqueue(&fila, novaPeca);
                        printf(">>> Nova peca adicionada a fila: [%c %d]\n", novaPeca.nome, novaPeca.id);
                    } else {
                        printf(">>> Erro: Pilha de reserva cheia! Nao e possivel reservar mais pecas.\n");
                    }
                } else {
                    printf(">>> Erro: Fila vazia! Nao ha pecas para reservar.\n");
                }
                break;
                
            case 3: // Usar peça reservada (pop da pilha)
                if (!pilhaVazia(&pilha)) {
                    Peca pecaUsada = pop(&pilha);
                    printf(">>> Peca reservada usada: [%c %d]\n", pecaUsada.nome, pecaUsada.id);
                } else {
                    printf(">>> Erro: Pilha de reserva vazia! Nao ha pecas reservadas para usar.\n");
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
}

// Inicializa a pilha com valores padrão
void inicializarPilha(Pilha *pilha) {
    pilha->topo = -1;
    pilha->tamanho = 0;
}

// Verifica se a fila está vazia
int filaVazia(Fila *fila) {
    return fila->tamanho == 0;
}

// Verifica se a fila está cheia
int filaCheia(Fila *fila) {
    return fila->tamanho == TAMANHO_FILA;
}

// Verifica se a pilha está vazia
int pilhaVazia(Pilha *pilha) {
    return pilha->tamanho == 0;
}

// Verifica se a pilha está cheia
int pilhaCheia(Pilha *pilha) {
    return pilha->tamanho == TAMANHO_PILHA;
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

// Adiciona uma peça ao topo da pilha
void push(Pilha *pilha, Peca peca) {
    if (!pilhaCheia(pilha)) {
        pilha->topo++;
        pilha->pecas[pilha->topo] = peca;
        pilha->tamanho++;
    }
}

// Remove e retorna a peça do topo da pilha
Peca pop(Pilha *pilha) {
    Peca pecaVazia = {' ', -1}; // Peça vazia para retorno de erro
    
    if (!pilhaVazia(pilha)) {
        Peca pecaRemovida = pilha->pecas[pilha->topo];
        pilha->topo--;
        pilha->tamanho--;
        return pecaRemovida;
    }
    
    return pecaVazia;
}

// Gera uma peça aleatória com ID único
Peca gerarPeca(int *contador_id) {
    char tiposPecas[NUM_TIPOS_PECAS] = {'I', 'O', 'T', 'L'};
    Peca novaPeca;
    
    // Selecionar tipo aleatório
    int indiceTipo = rand() % NUM_TIPOS_PECAS;
    novaPeca.nome = tiposPecas[indiceTipo];
    
    // Atribuir ID único
    novaPeca.id = *contador_id;
    (*contador_id)++;
    
    return novaPeca;
}

// Exibe o estado atual da fila e pilha
void exibirEstado(Fila *fila, Pilha *pilha) {
    printf("=== ESTADO ATUAL ===\n");
    
    // Exibir fila de peças
    printf("Fila de pecas: ");
    if (filaVazia(fila)) {
        printf("Vazia");
    } else {
        int indice = fila->frente;
        for (int i = 0; i < fila->tamanho; i++) {
            printf("[%c %d] ", fila->pecas[indice].nome, fila->pecas[indice].id);
            indice = (indice + 1) % TAMANHO_FILA;
        }
    }
    printf("\n");
    
    // Exibir pilha de reserva
    printf("Pilha de reserva (Topo -> Base): ");
    if (pilhaVazia(pilha)) {
        printf("Vazia");
    } else {
        for (int i = pilha->topo; i >= 0; i--) {
            printf("[%c %d] ", pilha->pecas[i].nome, pilha->pecas[i].id);
        }
    }
    printf("\n");
    printf("====================\n");
}

// Mostra o menu de opções
void mostrarMenu() {
    printf("\n--- OPCOES DISPONIVEIS ---\n");
    printf("1 - Jogar peca\n");
    printf("2 - Reservar peca\n");
    printf("3 - Usar peca reservada\n");
    printf("0 - Sair\n");
    printf("---------------------------\n");
}