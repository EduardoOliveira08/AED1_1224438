/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 07/12/2026
Objetivo    : Percorre uma árvore binária por níveis utilizando BFS.
Dificuldade : Fazer a funçao da BFS
Uso de IA   : Usei para saber o funcionamento da BFS.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int valor;
    struct Node *esquerda;
    struct Node *direita;
}Node;

Node *criar_node(int valor);
Node *inserir(Node *raiz, int valor);
void BFS(Node *raiz);
void liberar(Node *raiz);

int main(){
    int C, n = 1;
    scanf("%d", &C);
    while(C--){
        Node *raiz = NULL;
        int N, i, inserido;
        scanf("%d", &N);
        for(i = 0; i < N; i++){
            scanf("%d", &inserido);
            raiz = inserir(raiz, inserido);
        }

        printf("Case %d:\n", n++);
        BFS(raiz);
        printf("\n");
        free(raiz);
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

Node *inserir(Node *raiz, int valor){
    if(raiz == NULL){
        return criar_node(valor);
    }

    if(valor < raiz->valor){
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }
    else if(valor > raiz->valor){
        raiz->direita = inserir(raiz->direita, valor);
    }
    return raiz;
}

void BFS(Node *raiz){
    if(raiz == NULL){
        return;
    }
    
    struct Node* fila[500];
    int inicio = 0;
    int fim = 0;

    printf("%d", raiz->valor);
    if(raiz->esquerda != NULL) fila[fim++] = raiz->esquerda;
    if(raiz->direita != NULL) fila[fim++] = raiz->direita;
    
    while(inicio < fim){
        struct Node* atual = fila[inicio++];
        printf(" %d", atual->valor);

        if(atual->esquerda != NULL){
            fila[fim++] = atual->esquerda;
        }
        if(atual->direita != NULL){
            fila[fim++] = atual->direita;
        }
    }
    printf("\n");
}

void liberar(Node *raiz){
    if(raiz == NULL){
        return;
    }

    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz);
}
