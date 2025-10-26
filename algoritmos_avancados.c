#include <stdio.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NOME 50
#define HASH_SIZE 10

// Estruturas para o Nível Novato (Árvore Binária)
typedef struct Sala {
    char nome[MAX_NOME];
    struct Sala* esquerda;
    struct Sala* direita;
} Sala;

// Estruturas para o Nível Aventureiro (Árvore BST)
typedef struct Pista {
    char texto[MAX_NOME];
    struct Pista* esquerda;
    struct Pista* direita;
} Pista;

// Estruturas para o Nível Mestre (Tabela Hash)
typedef struct ListaPistas {
    char pista[MAX_NOME];
    struct ListaPistas* proxima;
} ListaPistas;

typedef struct Suspeito {
    char nome[MAX_NOME];
    int contador;
    ListaPistas* pistas;
    struct Suspeito* proximo;
} Suspeito;

// Funções do Nível Novato
Sala* criarSala(const char* nome) {
    Sala* novaSala = (Sala*)malloc(sizeof(Sala));
    strcpy(novaSala->nome, nome);
    novaSala->esquerda = novaSala->direita = NULL;
    return novaSala;
}

void explorarSalas(Sala* sala) {
    if (!sala) return;
    
    char opcao;
    Sala* atual = sala;
    
    while (1) {
        printf("\nVocê está na %s", atual->nome);
        printf("\nOpções: (e)squerda, (d)ireita, (s)air: ");
        scanf(" %c", &opcao);
        
        if (opcao == 's') break;
        else if (opcao == 'e') {
            if (atual->esquerda)
                atual = atual->esquerda;
            else
                printf("\nNão há sala à esquerda!");
        }
        else if (opcao == 'd') {
            if (atual->direita)
                atual = atual->direita;
            else
                printf("\nNão há sala à direita!");
        }
    }
}

// Funções do Nível Aventureiro
Pista* criarPista(const char* texto) {
    Pista* novaPista = (Pista*)malloc(sizeof(Pista));
    strcpy(novaPista->texto, texto);
    novaPista->esquerda = novaPista->direita = NULL;
    return novaPista;
}

Pista* inserirPista(Pista* raiz, const char* texto) {
    if (!raiz)
        return criarPista(texto);
        
    int comparacao = strcmp(texto, raiz->texto);
    if (comparacao < 0)
        raiz->esquerda = inserirPista(raiz->esquerda, texto);
    else if (comparacao > 0)
        raiz->direita = inserirPista(raiz->direita, texto);
        
    return raiz;
}

void listarPistas(Pista* raiz) {
    if (!raiz) return;
    
    listarPistas(raiz->esquerda);
    printf("%s\n", raiz->texto);
    listarPistas(raiz->direita);
}

// Funções do Nível Mestre
unsigned int hashFunction(const char* nome) {
    unsigned int hash = 0;
    for (int i = 0; nome[i]; i++)
        hash = (hash * 31 + nome[i]) % HASH_SIZE;
    return hash;
}

Suspeito* tabelaHash[HASH_SIZE] = {NULL};

void adicionarPistaAoSuspeito(Suspeito* suspeito, const char* pista) {
    ListaPistas* novaPista = (ListaPistas*)malloc(sizeof(ListaPistas));
    strcpy(novaPista->pista, pista);
    novaPista->proxima = suspeito->pistas;
    suspeito->pistas = novaPista;
    suspeito->contador++;
}

void inserirHash(const char* nomeSuspeito, const char* pista) {
    unsigned int indice = hashFunction(nomeSuspeito);
    
    Suspeito* atual = tabelaHash[indice];
    while (atual) {
        if (strcmp(atual->nome, nomeSuspeito) == 0) {
            adicionarPistaAoSuspeito(atual, pista);
            return;
        }
        atual = atual->proximo;
    }
    
    Suspeito* novoSuspeito = (Suspeito*)malloc(sizeof(Suspeito));
    strcpy(novoSuspeito->nome, nomeSuspeito);
    novoSuspeito->contador = 0;
    novoSuspeito->pistas = NULL;
    novoSuspeito->proximo = tabelaHash[indice];
    tabelaHash[indice] = novoSuspeito;
    
    adicionarPistaAoSuspeito(novoSuspeito, pista);
}

void mostrarSuspeitos() {
    Suspeito* maisProvavel = NULL;
    
    for (int i = 0; i < HASH_SIZE; i++) {
        Suspeito* atual = tabelaHash[i];
        while (atual) {
            printf("\nSuspeito: %s (Pistas: %d)\n", atual->nome, atual->contador);
            ListaPistas* pista = atual->pistas;
            while (pista) {
                printf("- %s\n", pista->pista);
                pista = pista->proxima;
            }
            
            if (!maisProvavel || atual->contador > maisProvavel->contador)
                maisProvavel = atual;
                
            atual = atual->proximo;
        }
    }
    
    if (maisProvavel)
        printf("\nSuspeito mais provável: %s com %d pistas\n", 
               maisProvavel->nome, maisProvavel->contador);
}

int main() {
    // Nível Novato: Criação da mansão
    printf("\n=== Nível Novato: Exploração da Mansão ===\n");
    Sala* mansao = criarSala("Hall de Entrada");
    mansao->esquerda = criarSala("Biblioteca");
    mansao->direita = criarSala("Cozinha");
    mansao->esquerda->esquerda = criarSala("Escritório");
    mansao->esquerda->direita = criarSala("Sala de Estar");
    mansao->direita->direita = criarSala("Jardim de Inverno");
    
    explorarSalas(mansao);
    
    // Nível Aventureiro: Coleta de Pistas
    printf("\n=== Nível Aventureiro: Registro de Pistas ===\n");
    Pista* pistas = NULL;
    pistas = inserirPista(pistas, "Pegadas molhadas no corredor");
    pistas = inserirPista(pistas, "Janela quebrada na biblioteca");
    pistas = inserirPista(pistas, "Cofre aberto no escritório");
    pistas = inserirPista(pistas, "Luvas ensanguentadas na cozinha");
    
    printf("Pistas encontradas (em ordem):\n");
    listarPistas(pistas);
    
    // Nível Mestre: Análise de Suspeitos
    printf("\n=== Nível Mestre: Análise de Suspeitos ===\n");
    inserirHash("Mordomo", "Pegadas molhadas no corredor");
    inserirHash("Mordomo", "Luvas ensanguentadas na cozinha");
    inserirHash("Cozinheira", "Luvas ensanguentadas na cozinha");
    inserirHash("Jardineiro", "Janela quebrada na biblioteca");
    inserirHash("Jardineiro", "Pegadas molhadas no corredor");
    inserirHash("Bibliotecária", "Cofre aberto no escritório");
    
    mostrarSuspeitos();
    
    return 0;
}
