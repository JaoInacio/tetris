#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definições de constantes
#define FILA_CAPACIDADE 5
#define PILHA_CAPACIDADE 3
#define TIPOS_PECAS 4

// Estrutura para representar uma peça
typedef struct {
    char nome;
    int id;
} Peca;

// Estruturas para fila circular
typedef struct {
    Peca elementos[FILA_CAPACIDADE];
    int frente;
    int tras;
    int tamanho;
    int proximo_id;
} Fila;

// Estrutura para pilha
typedef struct {
    Peca elementos[PILHA_CAPACIDADE];
    int topo;
    int tamanho;
} Pilha;

// Variáveis globais para os três níveis
Fila fila;
Pilha pilha;

// Protótipos de funções
void inicializarSistema();
Peca gerarPeca(int id);
void exibirEstado();
void limparBuffer();

// Nível 1 - Básico
void exibirMenuNivel1();
void jogarPecaNivel1();
void inserirPecaNivel1();

// Nível 2 - Intermediário
void exibirMenuNivel2();
void jogarPecaNivel2();
void reservarPeca();
void usarPecaReservada();

// Nível 3 - Avançado
void exibirMenuNivel3();
void jogarPecaNivel3();
void trocarPecaAtual();
void trocaMultipla();

// Funções auxiliares para fila e pilha
int filaVazia(Fila *f);
int filaCheia(Fila *f);
void enfileirar(Fila *f, Peca peca);
Peca desenfileirar(Fila *f);
int pilhaVazia(Pilha *p);
int pilhaCheia(Pilha *p);
void empilhar(Pilha *p, Peca peca);
Peca desempilhar(Pilha *p);

/**
 * Inicializa o sistema com peças iniciais
 */
void inicializarSistema() {
    // Inicializar fila
    fila.frente = 0;
    fila.tras = -1;
    fila.tamanho = 0;
    fila.proximo_id = 0;
    
    // Inicializar pilha
    pilha.topo = -1;
    pilha.tamanho = 0;
    
    // Gerar peças iniciais para a fila
    for (int i = 0; i < FILA_CAPACIDADE; i++) {
        Peca novaPeca = gerarPeca(fila.proximo_id++);
        enfileirar(&fila, novaPeca);
    }
}

/**
 * Gera uma peça aleatória com ID único
 */
Peca gerarPeca(int id) {
    Peca peca;
    peca.id = id;
    
    // Tipos de peças do Tetris: I, O, T, L
    char tipos[] = {'I', 'O', 'T', 'L'};
    peca.nome = tipos[rand() % TIPOS_PECAS];
    
    return peca;
}

/**
 * Exibe o estado atual da fila e pilha
 */
void exibirEstado(int nivel) {
    printf("\n=== ESTADO ATUAL ===\n");
    
    // Exibir fila de peças
    printf("Fila de peças: ");
    if (fila.tamanho == 0) {
        printf("Vazia");
    } else {
        int i = fila.frente;
        for (int count = 0; count < fila.tamanho; count++) {
            printf("[%c %d] ", fila.elementos[i].nome, fila.elementos[i].id);
            i = (i + 1) % FILA_CAPACIDADE;
        }
    }
    printf("\n");
    
    // Exibir pilha de reserva (apenas para níveis 2 e 3)
    if (nivel >= 2) {
        printf("Pilha de reserva (Topo -> Base): ");
        if (pilha.tamanho == 0) {
            printf("Vazia");
        } else {
            for (int i = pilha.topo; i >= 0; i--) {
                printf("[%c %d] ", pilha.elementos[i].nome, pilha.elementos[i].id);
            }
        }
        printf("\n");
    }
}

/**
 * Limpa o buffer de entrada
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ==================== FUNÇÕES AUXILIARES ====================

int filaVazia(Fila *f) {
    return f->tamanho == 0;
}

int filaCheia(Fila *f) {
    return f->tamanho == FILA_CAPACIDADE;
}

void enfileirar(Fila *f, Peca peca) {
    if (filaCheia(f)) {
        return;
    }
    f->tras = (f->tras + 1) % FILA_CAPACIDADE;
    f->elementos[f->tras] = peca;
    f->tamanho++;
}

Peca desenfileirar(Fila *f) {
    if (filaVazia(f)) {
        Peca vazia = {' ', -1};
        return vazia;
    }
    Peca peca = f->elementos[f->frente];
    f->frente = (f->frente + 1) % FILA_CAPACIDADE;
    f->tamanho--;
    return peca;
}

int pilhaVazia(Pilha *p) {
    return p->tamanho == 0;
}

int pilhaCheia(Pilha *p) {
    return p->tamanho == PILHA_CAPACIDADE;
}

void empilhar(Pilha *p, Peca peca) {
    if (pilhaCheia(p)) {
        return;
    }
    p->topo++;
    p->elementos[p->topo] = peca;
    p->tamanho++;
}

Peca desempilhar(Pilha *p) {
    if (pilhaVazia(p)) {
        Peca vazia = {' ', -1};
        return vazia;
    }
    Peca peca = p->elementos[p->topo];
    p->topo--;
    p->tamanho--;
    return peca;
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 1 ====================

void jogarPecaNivel1() {
    if (filaVazia(&fila)) {
        printf("ERRO: Nao ha pecas na fila para jogar!\n");
        return;
    }
    
    Peca pecaJogada = desenfileirar(&fila);
    printf("SUCESSO: Peça [%c %d] jogada!\n", pecaJogada.nome, pecaJogada.id);
    
    // Adicionar nova peça para manter a fila cheia
    Peca novaPeca = gerarPeca(fila.proximo_id++);
    enfileirar(&fila, novaPeca);
}

void inserirPecaNivel1() {
    if (filaCheia(&fila)) {
        printf("ERRO: Fila cheia! Nao e possivel adicionar mais pecas.\n");
        return;
    }
    
    Peca novaPeca = gerarPeca(fila.proximo_id++);
    enfileirar(&fila, novaPeca);
    printf("SUCESSO: Nova peca [%c %d] adicionada a fila!\n", novaPeca.nome, novaPeca.id);
}

void exibirMenuNivel1() {
    int opcao;
    
    do {
        exibirEstado(1);
        
        printf("\n=== TETRIS STACK - NIVEL 1 (BASICO) ===\n");
        printf("=======================================\n");
        printf("1. Jogar peca (dequeue)\n");
        printf("2. Inserir nova peca (enqueue)\n");
        printf("0. Voltar ao menu principal\n");
        printf("=======================================\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1: jogarPecaNivel1(); break;
            case 2: inserirPecaNivel1(); break;
            case 0: printf("Voltando ao menu principal...\n"); break;
            default: printf("ERRO: Opcao invalida!\n");
        }
        
        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 0);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 2 ====================

void jogarPecaNivel2() {
    if (filaVazia(&fila)) {
        printf("ERRO: Nao ha pecas na fila para jogar!\n");
        return;
    }
    
    Peca pecaJogada = desenfileirar(&fila);
    printf("SUCESSO: Peça [%c %d] jogada!\n", pecaJogada.nome, pecaJogada.id);
    
    // Adicionar nova peça para manter a fila cheia
    Peca novaPeca = gerarPeca(fila.proximo_id++);
    enfileirar(&fila, novaPeca);
}

void reservarPeca() {
    if (filaVazia(&fila)) {
        printf("ERRO: Nao ha pecas na fila para reservar!\n");
        return;
    }
    
    if (pilhaCheia(&pilha)) {
        printf("ERRO: Pilha de reserva cheia! Nao e possivel reservar mais pecas.\n");
        return;
    }
    
    Peca pecaReservada = desenfileirar(&fila);
    empilhar(&pilha, pecaReservada);
    
    // Adicionar nova peça para manter a fila cheia
    Peca novaPeca = gerarPeca(fila.proximo_id++);
    enfileirar(&fila, novaPeca);
    
    printf("SUCESSO: Peça [%c %d] reservada!\n", pecaReservada.nome, pecaReservada.id);
}

void usarPecaReservada() {
    if (pilhaVazia(&pilha)) {
        printf("ERRO: Nao ha pecas reservadas para usar!\n");
        return;
    }
    
    Peca pecaUsada = desempilhar(&pilha);
    printf("SUCESSO: Peça reservada [%c %d] usada!\n", pecaUsada.nome, pecaUsada.id);
}

void exibirMenuNivel2() {
    int opcao;
    
    do {
        exibirEstado(2);
        
        printf("\n=== TETRIS STACK - NIVEL 2 (INTERMEDIARIO) ===\n");
        printf("==============================================\n");
        printf("1. Jogar peca da frente da fila\n");
        printf("2. Reservar peca (fila -> pilha)\n");
        printf("3. Usar peca reservada (da pilha)\n");
        printf("0. Voltar ao menu principal\n");
        printf("==============================================\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1: jogarPecaNivel2(); break;
            case 2: reservarPeca(); break;
            case 3: usarPecaReservada(); break;
            case 0: printf("Voltando ao menu principal...\n"); break;
            default: printf("ERRO: Opcao invalida!\n");
        }
        
        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 0);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 3 ====================

void jogarPecaNivel3() {
    if (filaVazia(&fila)) {
        printf("ERRO: Nao ha pecas na fila para jogar!\n");
        return;
    }
    
    Peca pecaJogada = desenfileirar(&fila);
    printf("SUCESSO: Peça [%c %d] jogada!\n", pecaJogada.nome, pecaJogada.id);
    
    // Adicionar nova peça para manter a fila cheia
    Peca novaPeca = gerarPeca(fila.proximo_id++);
    enfileirar(&fila, novaPeca);
}

void trocarPecaAtual() {
    if (filaVazia(&fila)) {
        printf("ERRO: Nao ha pecas na fila para trocar!\n");
        return;
    }
    
    if (pilhaVazia(&pilha)) {
        printf("ERRO: Nao ha pecas reservadas para trocar!\n");
        return;
    }
    
    // Remover peça da frente da fila
    Peca pecaFila = desenfileirar(&fila);
    
    // Remover peça do topo da pilha
    Peca pecaPilha = desempilhar(&pilha);
    
    // Colocar a peça da pilha na fila
    enfileirar(&fila, pecaPilha);
    
    // Colocar a peça da fila na pilha
    empilhar(&pilha, pecaFila);
    
    printf("SUCESSO: Troca realizada entre [%c %d] (fila) e [%c %d] (pilha)!\n", 
           pecaFila.nome, pecaFila.id, pecaPilha.nome, pecaPilha.id);
}

void trocaMultipla() {
    if (fila.tamanho < 3) {
        printf("ERRO: A fila precisa ter pelo menos 3 pecas para troca multipla!\n");
        return;
    }
    
    if (pilha.tamanho < 3) {
        printf("ERRO: A pilha precisa ter pelo menos 3 pecas para troca multipla!\n");
        return;
    }
    
    printf("SUCESSO: Troca multipla realizada!\n");
    
    // Arrays temporários para armazenar as peças
    Peca tempFila[3];
    Peca tempPilha[3];
    
    // Remover 3 peças da frente da fila
    for (int i = 0; i < 3; i++) {
        tempFila[i] = desenfileirar(&fila);
    }
    
    // Remover 3 peças do topo da pilha
    for (int i = 0; i < 3; i++) {
        tempPilha[i] = desempilhar(&pilha);
    }
    
    // Colocar as peças da pilha na fila (na ordem inversa para manter a sequência)
    for (int i = 2; i >= 0; i--) {
        enfileirar(&fila, tempPilha[i]);
    }
    
    // Colocar as peças da fila na pilha (na ordem inversa para manter LIFO)
    for (int i = 0; i < 3; i++) {
        empilhar(&pilha, tempFila[i]);
    }
}

void exibirMenuNivel3() {
    int opcao;
    
    do {
        exibirEstado(3);
        
        printf("\n=== TETRIS STACK - NIVEL 3 (AVANCADO) ===\n");
        printf("=========================================\n");
        printf("1. Jogar peca da frente da fila\n");
        printf("2. Reservar peca (fila -> pilha)\n");
        printf("3. Usar peca reservada (da pilha)\n");
        printf("4. Trocar peca atual (fila <-> pilha)\n");
        printf("5. Troca multipla (3 primeiros <-> 3 da pilha)\n");
        printf("0. Voltar ao menu principal\n");
        printf("=========================================\n");
        printf("Escolha uma opcao: ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1: jogarPecaNivel3(); break;
            case 2: reservarPeca(); break;
            case 3: usarPecaReservada(); break;
            case 4: trocarPecaAtual(); break;
            case 5: trocaMultipla(); break;
            case 0: printf("Voltando ao menu principal...\n"); break;
            default: printf("ERRO: Opcao invalida!\n");
        }
        
        if (opcao != 0) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 0);
}

// ==================== FUNÇÃO PRINCIPAL ====================

void exibirMenuPrincipal() {
    int opcao;
    
    // Inicializar sistema com valores aleatórios
    srand(time(NULL));
    inicializarSistema();
    
    do {
        printf("\n=== TETRIS STACK - SISTEMA DE GERENCIAMENTO ===\n");
        printf("===============================================\n");
        printf("1. Nivel 1: Sistema Basico (Fila apenas)\n");
        printf("2. Nivel 2: Sistema Intermediario (Fila + Pilha)\n");
        printf("3. Nivel 3: Sistema Avancado (Operacoes Avancadas)\n");
        printf("4. Sair\n");
        printf("===============================================\n");
        printf("Escolha uma opcao: ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("ERRO: Entrada invalida!\n");
            limparBuffer();
            continue;
        }
        limparBuffer();
        
        switch (opcao) {
            case 1: exibirMenuNivel1(); break;
            case 2: exibirMenuNivel2(); break;
            case 3: exibirMenuNivel3(); break;
            case 4: printf("\nObrigado por jogar Tetris Stack! Encerrando...\n"); break;
            default: printf("ERRO: Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 4);
}

int main() {
    printf("Bem-vindo ao Tetris Stack - Sistema de Gerenciamento de Pecas!\n");
    printf("==============================================================\n");
    
    exibirMenuPrincipal();
    
    return 0;
}
