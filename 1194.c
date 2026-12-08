/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 07/12/2026
Objetivo    : Reconstrói uma árvore binária a partir dos percursos em pré-ordem e em ordem, gerando a pós-ordem.
Dificuldade : A parte de reconstrucao de arvore
Uso de IA   : Sim, para me ajudar na lógica da reconstrucao.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node{
    char letra;
    struct Node *esquerda;
    struct Node *direita;
}Node;

Node *criar_node(const char letra);
Node *construir(char prefixa[], char infixa[], int inicio, int fim, int *pos);
void Posfixa(Node *raiz);
void liberar(Node *raiz);

int main(){
    int C;
    scanf("%d", &C);
    int N;
    char prefixa[55], infixa[55];
    while(C--){
        scanf("%d %s %s", &N, prefixa, infixa);

        int pos = 0;

        Node *raiz = construir(prefixa, infixa, 0, N-1, &pos);

        Posfixa(raiz);
        printf("\n");
        liberar(raiz);
    }

    return 0;
}

Node *criar_node(const char letra){
    Node *novo = (Node *) malloc(sizeof(Node));

    if(novo == NULL){
        return NULL;
    }

    novo->letra = letra;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

Node *construir(char prefixa[], char infixa[], int inicio, int fim, int *pos){
    if(inicio > fim){
        return NULL;
    }

    char raiz = prefixa[(*pos)++];
    Node *novo = criar_node(raiz);

    int i = inicio;

    while(infixa[i] != raiz) i++;

    novo->esquerda = construir(prefixa, infixa, inicio, i - 1, pos);
    novo->direita = construir(prefixa, infixa, i + 1, fim, pos);
    return novo;
}

void Posfixa(Node *raiz){
    if(raiz == NULL){
        return;
    }

    Posfixa(raiz->esquerda);
    Posfixa(raiz->direita);
    printf("%c", raiz->letra);
}

void liberar(Node *raiz){
    if(raiz == NULL){
        return;
    }

    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz);
}
