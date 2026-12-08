/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 07/12/2026
Objetivo    : Gera e imprime matrizes quadradas com valores em potências de 2.
Dificuldade : De fazer as posições da matriz serem potencias
Uso de IA   : Sim, usei no problema que relatei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int **alocar_matriz(int n){
    int **matriz = malloc((size_t)n * sizeof(int));
    if(matriz == NULL){
        return NULL;
    }

    for(int i = 0; i < n; i++){
        matriz[i] = malloc((size_t)n * sizeof(int));

        if(matriz[i] == NULL){
            for(int k = 0; k < i; k++){
                free(matriz[k]);
            }

            free(matriz);
            return NULL;
        }
    }

    return matriz;
}

int liberar(int **matriz, int n){
    if(matriz == NULL){
        return;
    }
    
    for(int i = 0; i < n; i++){
        free(matriz[i]);
    }

    free(matriz);
}

int main(){
    int n;
    
    while(scanf("%d", &n) && n != 0){
        int **matriz = alocar_matriz(n);

        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                matriz[i][j] = 1 << (i+j);
            }
        }

        int maior = 1 << (2*n - 2);
        int T=0;
        while(maior > 0){
            T++;
            maior /= 10;
        }

        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                printf("%*d", T, matriz[i][j]);

                if(j < n - 1){
                    printf(" ");
                }
            }
            printf("\n");
        }

        printf("\n");

        liberar(matriz, n);
    }
    
    return 0;
}
