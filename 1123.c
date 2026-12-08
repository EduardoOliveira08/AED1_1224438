/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 07/12/2026
Objetivo    : Calcula o menor caminho até uma rota obrigatória usando Dijkstra.
Dificuldade : Realizar o algoritmo de dijkstra.
Uso de IA   : Usei para realizar o algoritmo de Dijkstra.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

#define INF 1000000000

int **alocar_matriz(int n){
    int **matriz = malloc(n * sizeof(int *));

    if(matriz == NULL){
        return NULL;
    }

    for(int i = 0; i < n; i++){
        matriz[i] = malloc(n * sizeof(int));
        if(matriz[i] == NULL){
            for(int j = 0; j < i; j++){
                free(matriz[j]);
            }

            free(matriz);
            return NULL;
        }
    }

    return matriz;
}

void liberar_matriz(int **matriz, int n){
    for(int i = 0; i < n; i++){
        free(matriz[i]);
    }

    free(matriz);
}

int main(){
    int N, M, C, K;

    while(scanf("%d %d %d %d", &N, &M, &C, &K) == 4){
        if(N == 0 && M == 0 && C == 0 && K == 0){
            break;
        }

        int **grafo = alocar_matriz(N);
        if(grafo == NULL){
            return 1;
        }

        for(int i = 0; i < N; i++){
            for(int j = 0; j < N; j++){
                grafo[i][j] = INF;
            }

            grafo[i][i] = 0;
        }

        for(int i = 0; i < M; i++){
            int U, V, P;
            scanf("%d %d %d", &U, &V, &P);

            grafo[U][V] = P;
            grafo[V][U] = P;
        }

        int *sufixo = malloc(N * sizeof(int));
        int *dist = malloc(N * sizeof(int));
        int *visitado = calloc(N,sizeof(int));

        if(sufixo == NULL || dist == NULL || visitado == NULL){
            free(sufixo);
            free(dist);
            free(visitado);
            liberar_matriz(grafo, N);
            return 1;
        }

        sufixo[C-1] = 0;

        for(int i = C-2; i >= 0; i--){
            sufixo[i] = sufixo[i+1] + grafo[i][i+1];
        }

        for(int i = 0; i < N; i++){
            dist[i] = INF;
        }

        dist[K] = 0;

        for(int i = 0; i < N; i ++){
            int u = -1;
            int menor = INF;

            for(int j = 0; j < N; j++){
                if(!visitado[j] && dist[j] < menor){
                    menor = dist[j];
                    u = j;
                }
            }

            if(u == -1){
                break;
            }

            visitado[u] = 1;

            if(u < C){
                continue;
            }

            for(int s = 0; s < N; s++){
                if(grafo[u][s] != INF && dist[u] + grafo[u][s] < dist[s]){
                    dist[s] = dist[u] + grafo[u][s];
                }
            }
        }

        int resposta = INF;

        for(int i = 0; i < C; i++){
            int total = dist[i] + sufixo[i];
            
            if(total < resposta){
                resposta = total;
            }
        }

        printf("%d\n", resposta);

        free(sufixo);
        free(dist);
        free(visitado);
        liberar_matriz(grafo, N);
    }

    return 0;
}
