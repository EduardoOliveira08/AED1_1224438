/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<numeroDoProblema>>
Data        : 07/12/2026
Objetivo    : Constrói uma árvore binária de busca e organiza em pré-ordem, em ordem e pós-ordem
Dificuldade : Não se apresentou dificuldades.
Uso de IA   : Não houve o uso.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int valor;
    struct Node *esquerda;
    struct Node *direita;
}Node;

Node *criar_node(int valor);
Node *insere(Node *raiz, int valor);
void liberar(Node *raiz);
void Prefixa(Node *raiz);
void Infixa(Node *raiz);
void Posfixa(Node *raiz);

int main(){
    int C, n = 1;
    scanf("%d", &C);
    while(C--){
        Node *raiz = NULL;
        int N, i, inserido;
        scanf("%d", &N);
        for(i = 0; i < N; i++){
            scanf("%d", &inserido);
            raiz = insere(raiz, inserido);
        }

        printf("Case %d:\n", n++);
        printf("Pre.: ");
        Prefixa(raiz);
        printf("\nIn.: ");
        Infixa(raiz);
        printf("\nPost.: ");
        Posfixa(raiz);
        printf("\n\n");
        liberar(raiz);
    }
    return 0;
}

Node *criar_node(int valor){
    Node *novo = (Node *) malloc(sizeof(Node));

    if(novo == NULL){
        return NULL;
    }

    novo->valor = valor;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

Node *insere(Node *raiz, int valor){
    if(raiz == NULL){
        return criar_node(valor);
    }

    if(valor < raiz->valor){
        raiz->esquerda = insere(raiz->esquerda, valor);
    }
    else if(valor > raiz->valor){
        raiz->direita = insere(raiz->direita, valor);
    }
    return raiz;
}

void Prefixa(Node *raiz){
    if(raiz == NULL){
        return;
    }

    printf("%d ", raiz->valor);
    Prefixa(raiz->esquerda);
    Prefixa(raiz->direita);
}

void Infixa(Node *raiz){
    if(raiz == NULL){
        return;
    }

    Infixa(raiz->esquerda);
    printf("%d ", raiz->valor);
    Infixa(raiz->direita);
}

void Posfixa(Node *raiz){
    if(raiz == NULL){
        return;
    }

    Posfixa(raiz->esquerda);
    Posfixa(raiz->direita);
    printf("%d ", raiz->valor);
}

void liberar(Node *raiz){
    if(raiz == NULL){
        return;
    }

    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz);
}
