/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 07/12/2026
Objetivo    : Conta os vértices alcançáveis usando DFS.
Dificuldade : Não tive grandes dificuldades
Uso de IA   : Não usei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#define vertex int

typedef struct Grafo *Grafo;
typedef struct Node *link;

struct Grafo{
    int V;
    int A;
    link *adj;
};

struct Node{
    vertex w;
    link prox;
};

void liberar(Grafo g, int v);
void adicionar(Grafo g, int origem, int destino){
    link novo_dest = malloc(sizeof *novo_dest);
    if(novo_dest == NULL) return;

    novo_dest->w = destino;
    novo_dest->prox = g->adj[origem];
    g->adj[origem] = novo_dest;

    link novo_origem = malloc(sizeof *novo_origem);
    if(novo_origem == NULL) return;

    novo_origem->w = origem;
    novo_origem->prox = g->adj[destino];
    g->adj[destino] = novo_origem;
}

void DFS(Grafo g, int atual, int *visitado, int *quantidade){
    visitado[atual] = 1;
    (*quantidade)++;

    link aux = g->adj[atual];

    while(aux != NULL){
        if(!visitado[aux->w]){
            DFS(g, aux->w, visitado, quantidade);
        }

        aux = aux->prox;
    }
}

int main(){
    int C;
    scanf("%d", &C);

    while(C--){
        int N, V, A;
        scanf("%d", &N);
        scanf("%d %d", &V, &A);
        int v1, v2;

        Grafo g = malloc(sizeof *g);
        if(g == NULL) return 1;
        g->A = A;
        g->V = V;

        int *visitado = calloc(V, sizeof(int));
        if(visitado == NULL) return 1;
        g->adj = calloc(V, sizeof(link));
        if(g->adj == NULL){
            free(visitado);
            free(g);
            return 1;
        }

        for(int i = 0; i < A; i++){
            scanf("%d %d", &v1,&v2);
            adicionar(g, v1, v2);
        }

        int quantidade = 0;
        DFS(g, N, visitado, &quantidade);

        printf("%d\n", 2 * (quantidade - 1));
        free(visitado);
        liberar(g, V);
    }
}

void liberar(Grafo g, int v){
    int i;
    link aux, temp;

    for(i = 0; i < v; i++){
        aux = g->adj[i];

        while(aux != NULL){
            temp = aux;
            aux = aux->prox;
            free(temp);
        }
    }

    free(g->adj);
    free(g);
}
