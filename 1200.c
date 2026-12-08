/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<numeroDoProblema>>
Data        : 07/12/2026
Objetivo    : Implementa uma árvore binária de busca com inserção, busca e percursos.
Dificuldade : O espaço que tinha no começo da impressao posfixa, infixa, prefixa.
Uso de IA   : Sim, justamente no problema que relatei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Node {
    char letra;
    struct Node *esquerda;
    struct Node *direita;
} Node;

Node *criar_node(char letra);
Node *insere(Node *raiz, char letra);
Node *buscar(Node *raiz, char chave);
void liberar(Node *raiz);
void infixa(Node *raiz, bool *primeiro);
void prefixa(Node *raiz, bool *primeiro);
void posfixa(Node *raiz, bool *primeiro);

int main(){
    Node *raiz = NULL;
    char comando[20];
    bool primeiro;

    while(scanf("%s", comando) != EOF){
        if(strcmp(comando, "I") == 0){
            char elemento;
            scanf(" %c", &elemento);
            raiz = insere(raiz, elemento);   
        }
        else if(strcmp(comando, "P") == 0){
            char elemento;
            scanf(" %c", &elemento);
            if(buscar(raiz, elemento) != NULL){
                printf("%c existe\n", elemento);
            }
            else{
                printf("%c nao existe\n", elemento);
            }
        }
        else if(strcmp(comando, "INFIXA") == 0){
            primeiro = true;
            infixa(raiz, &primeiro);
            printf("\n");
        }
        else if(strcmp(comando, "PREFIXA") == 0){
            primeiro = true;
            prefixa(raiz, &primeiro);
            printf("\n");
        }
        else if(strcmp(comando, "POSFIXA") == 0){
            primeiro = true;
            posfixa(raiz, &primeiro);
            printf("\n");
        }
    }

    liberar(raiz);

    return 0;
}

Node *criar_node(char letra){
    Node *novo = (Node*) malloc(sizeof(Node));
    if(novo == NULL){
        return NULL;
    }

    novo->letra = letra;
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

Node *insere(Node *raiz, char letra){
    if(raiz == NULL){
        return criar_node(letra);
    }

    if(letra < raiz->letra){
        raiz->esquerda = insere(raiz->esquerda, letra);
    } else if (letra > raiz->letra){
        raiz->direita = insere(raiz->direita, letra);
    }
    return raiz;
}

Node *buscar(Node *raiz, char chave){
    if(raiz == NULL || raiz->letra == chave){
        return raiz;
    }

    if(chave < raiz->letra){
        return buscar(raiz->esquerda, chave);
    }
    return buscar(raiz->direita, chave);
}

void prefixa(Node *raiz, bool *primeiro){
    if(raiz == NULL){
        return;
    }

    if (!*primeiro) printf(" ");
    printf("%c",raiz->letra);
    *primeiro = false;
    prefixa(raiz->esquerda, primeiro);
    prefixa(raiz->direita, primeiro);
}

void infixa(Node *raiz, bool *primeiro){
    if(raiz == NULL){
        return;
    }

    infixa(raiz->esquerda, primeiro);
    if (!*primeiro) printf(" ");
    printf("%c",raiz->letra);
    *primeiro = false;
    infixa(raiz->direita, primeiro);
}

void posfixa(Node *raiz, bool *primeiro){
    if(raiz == NULL){
        return;
    }

    posfixa(raiz->esquerda, primeiro);
    posfixa(raiz->direita, primeiro);
    if (!*primeiro) printf(" ");
    printf("%c",raiz->letra);
    *primeiro = false;
}

void liberar(Node *raiz){
    if(raiz == NULL){
        return;
    }

    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz);
}
