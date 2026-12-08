/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 07/12/2026
Objetivo    : Detecta ciclos em um grafo direcionado utilizando DFS.
Dificuldade : Encontrar os ciclos na main
Uso de IA   : Não usei
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int vertice;
    struct Node *prox;
} Node;

typedef struct Grafos{
    Node **lista;
} Grafos;

void adicionar(Grafos *g, int origem, int destino);
int DFS(Grafos *g, int atual, int estado[]);
void liberar(Grafos *g, int N);

int main(){
    int T;
    scanf("%d", &T);

    while(T--){
        int i, ciclo = 0;
        int N, M, A, B;
        int *estado;
        scanf("%d %d", &N, &M);

        Grafos *g = calloc(1, sizeof(Grafos));
        if(g == NULL) return 1;
        g->lista = calloc(N+1, sizeof(Node*));
        if(g->lista == NULL) return 1;
        estado = calloc(N+1, sizeof(int));

        for(i = 0; i < M; i++){
            scanf("%d %d", &A, &B);
            adicionar(g, A, B);
        }

        for(i = 1; i <= N; i++){
            if(estado[i] == 0){
                if(DFS(g, i, estado) == 1){
                    ciclo = 1;
                    break;
                }
            }
        }

        if(ciclo == 1){
            printf("SIM\n");
        }
        else{
            printf("NAO\n");
        }

        free(estado);
        liberar(g, N);
    }

    return 0;
}

int DFS(Grafos *g, int atual, int estado[]){
    estado[atual] = 1;
    Node *aux = g->lista[atual];

    while(aux != NULL){
        int vizinho = aux->vertice;
        if(estado[vizinho] == 0){
            int encontrado = DFS(g, vizinho, estado);

            if(encontrado == 1){
                return 1;
            }
        }
        else if(estado[vizinho] == 1){
            return 1;
        }
        
        aux = aux->prox;
    }

    estado[atual] = 2;
    return 0;
}

void adicionar(Grafos *g, int origem, int destino){
    Node *novo = (Node *) malloc(sizeof(Node));

    if(novo == NULL) return;

    novo->vertice = destino;
    novo->prox = g->lista[origem];
    g->lista[origem] = novo;
}

void liberar(Grafos *g, int N){
    int i;
    Node *atual, *tmp;

    if(g == NULL) return;

    if(g->lista != NULL){
        for(i = 0; i <= N; i++){
            atual = g->lista[i];

            while(atual != NULL){
                tmp = atual;
                atual = atual->prox;
                free(tmp);
            }
        }

        free(g->lista);
    }

    free(g);
}
