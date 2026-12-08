/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 07/12/2026
Objetivo    : Implementa uma árvore binária de busca com inserção, remoção e percursos.
Dificuldade : Não teve dificuldade, pois é parecido com o outro
Uso de IA   : Não usei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node{
    int valor;
    struct Node *esquerda;
    struct Node *direita;
} Node;

Node *criar_node(int valor);
Node *inserir(Node *raiz, int valor);
Node *buscar(Node *raiz, int chave);
Node *buscarMaior(Node *raiz);
Node *remover(Node *raiz, int chave);
void infixaAux(Node *raiz, int *primeiro);
void prefixaAux(Node *raiz, int *primeiro);
void posfixaAux(Node *raiz, int *primeiro);
void infixa(Node *raiz);
void prefixa(Node *raiz);
void posfixa(Node *raiz);
void liberar(Node *raiz);

int main(){
    Node *raiz = NULL;
    char comando[20];
    
    while(scanf("%s", comando) != EOF){
        if(strcmp(comando, "I") == 0){
            int elemento;
            scanf("%d", &elemento);
            raiz = inserir(raiz, elemento);
        }
        else if(strcmp(comando, "P") == 0){
            int elemento;
            scanf("%d", &elemento);
            if(buscar(raiz, elemento) != NULL){
                printf("%d existe\n", elemento);
            }
            else{
                printf("%d nao existe\n", elemento);
            }
        }
        else if(strcmp(comando, "R") == 0){
            int elemento;
            scanf("%d", &elemento);
            raiz = remover(raiz, elemento);
        }
        else if(strcmp(comando, "PREFIXA") == 0){
            prefixa(raiz);
            printf("\n");
        }
        else if(strcmp(comando, "INFIXA") == 0){
            infixa(raiz);
            printf("\n");
        }
        else if(strcmp(comando, "POSFIXA") == 0){
            posfixa(raiz);
            printf("\n");
        }
    }

    liberar(raiz);

    return 0;
}

Node *criar_node(int valor){
    Node *novo = malloc(sizeof(Node));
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

Node *buscar(Node *raiz, int chave){
    if(raiz == NULL || raiz->valor == chave){
        return raiz;
    }

    if(chave < raiz->valor){
        return buscar(raiz->esquerda, chave);
    }

    return buscar(raiz->direita, chave);
}

Node *buscarMaior(Node *raiz){
    while(raiz->direita != NULL){
        raiz = raiz->direita;
    }
    return raiz;
}

Node *remover(Node *raiz, int chave){
    if(raiz == NULL) return NULL;

    if(chave > raiz->valor){
        raiz->direita = remover(raiz->direita, chave);
    }
    else if(chave < raiz->valor){
        raiz->esquerda = remover(raiz->esquerda, chave);
    }
    else{
        if(raiz->esquerda == NULL && raiz->direita == NULL){
            free(raiz);
            return NULL;
        }
        else if(raiz->direita == NULL){
            Node *aux = raiz->esquerda;
            free(raiz);
            return aux;
        }
        else if(raiz->esquerda == NULL){
            Node *aux = raiz->direita;
            free(raiz);
            return aux;
        }
        else{
            Node *aux = buscarMaior(raiz->esquerda);
            raiz->valor = aux->valor;
            raiz->esquerda = remover(raiz->esquerda, aux->valor);
        }
    }

    return raiz;
}

void infixaAux(Node *raiz, int *primeiro){
    if(raiz == NULL){
        return;
    }

    infixaAux(raiz->esquerda, primeiro);
    if(*primeiro){
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
    else{
        printf(" %d", raiz->valor);
    }
    infixaAux(raiz->direita, primeiro);
}

void infixa(Node *raiz){
    int primeiro = 1;
    infixaAux(raiz, &primeiro);
}

void prefixaAux(Node *raiz, int *primeiro){
    if(raiz == NULL){
        return;
    }

    if(*primeiro){
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
    else{
        printf(" %d",raiz->valor);
    }
    prefixaAux(raiz->esquerda, primeiro);
    prefixaAux(raiz->direita, primeiro);
} 

void prefixa(Node *raiz){
    int primeiro = 1;
    prefixaAux(raiz, &primeiro);
}

void posfixaAux(Node *raiz, int *primeiro){
    if(raiz == NULL){
        return;
    }

    posfixaAux(raiz->esquerda, primeiro);
    posfixaAux(raiz->direita, primeiro);
    if(*primeiro){
        printf("%d", raiz->valor);
        *primeiro = 0;
    }
    else{
        printf(" %d", raiz->valor);
    }
}

void posfixa(Node *raiz){
    int primeiro = 1;
    posfixaAux(raiz, &primeiro);
}

void liberar(Node *raiz){
    if (raiz == NULL){
        return;
    }

    liberar(raiz->esquerda);
    liberar(raiz->direita);
    free(raiz);
}
