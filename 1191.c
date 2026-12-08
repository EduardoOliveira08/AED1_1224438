/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 07/12/2026
Objetivo    : Reconstrói uma árvore binária e imprime sua pós-ordem.
Dificuldade : A recontrução da arvore com caracteres.
Uso de IA   : Usei para reconstruir a arvore.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node{
    char letra;
    struct Node *esquerda;
    struct Node *direita;
}Node;

Node *criar_node(const char chave);
Node *reconstruir(char prefixa[], char infixa[], int inicio, int fim, int *pos);
void Posfixa(Node *raiz);
void liberar(Node *raiz);

int main(){
    char prefixa[30], infixa[30];

    while(scanf("%s %s", prefixa, infixa) != EOF){
        int pos = 0, tamanho;

        tamanho = strlen(prefixa);

        Node *raiz = reconstruir(prefixa, infixa, 0, tamanho-1, &pos);

        Posfixa(raiz);
        printf("\n");
        liberar(raiz);
    }
}

Node *criar_node(const char chave){
    Node *novo = (Node *)malloc(sizeof(Node));

    if(novo == NULL){
        return NULL;
    }

    novo->letra = chave;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

Node *reconstruir(char prefixa[], char infixa[], int inicio, int fim, int *pos){
    if(inicio > fim){
        return NULL;
    }

    char raiz = prefixa[(*pos)++];
    Node *novo = criar_node(raiz);

    int i = inicio;
    while(infixa[i] != raiz) i++;

    novo->esquerda = reconstruir(prefixa, infixa, inicio, i - 1, pos);
    novo->direita = reconstruir(prefixa, infixa, i + 1, fim, pos);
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
