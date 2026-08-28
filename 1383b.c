/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1383
Data        : 28/08/2026
Objetivo    : Realizar a verificação de um Sudoku.
Dificuldade : A verificação dos blocos. 
Uso de IA   : Usei IA para identificar se era necessário alocar o vetor vistos dinâmicamente.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int validar_linha(int **m){
    int i, j, k;

    for(i = 0; i < 9; i++){
        int vistos[10] = {0};
        for(j = 0; j < 9; j++){
            int num = m[i][j];
            if(vistos[num] == 1){
                return 0;
            }
            else{
                vistos[num] = 1;
            }
        }
    }
    return 1;
}

int validar_colunas(int **m){
    int i, j, k;

    for(i = 0; i < 9; i++){
        int vistos[10] = {0};
        for(j = 0; j < 9; j++){
            int num = m[j][i];
            if(vistos[num] == 1){
                return 0;
            }
            else{
                vistos[num] = 1;
            }
        }
    }
    return 1;
}

int validar_blocos(int **m){
    for(int i = 0; i < 9; i+=3){
        for(int j = 0; j < 9; j+=3){
            int vistos[10] = {0};

            for(int linha = i; linha < i + 3; linha++){
                for(int coluna = j; coluna < j + 3; coluna++){
                     int numero = m[linha][coluna];

                    if(vistos[numero] == 1){
                        return 0;
                    } else{
                        vistos[numero] = 1;
                    }
                }
            }
        }
    }
    return 1;
}

int main(){
    int n, k, i, j;
    scanf("%d", &n);

    for(k = 1; k <= n; k++){
        int **m;
        m = (int **) malloc(9 * sizeof(int*));
        if(m == NULL){
            printf("Erro de alocacao!\n");
            return 1;
        }

        for(i = 0; i < 9; i++){
            m[i] = (int *) malloc(9 * sizeof(int));
            if(m[i] == NULL){
                printf("Erro de alocacao!\n");
                return 1;
            }
        }

        for(i = 0; i < 9; i++){
            for(j = 0; j < 9; j++){
                scanf("%d", &m[i][j]);
            }
        }

        printf("Instancia %d\n", k);

        if(validar_linha(m) == 1 && validar_colunas(m) == 1 && validar_blocos(m) == 1){
            printf("SIM\n");
        }else{
            printf("NAO\n");
        }
        printf("\n");

        for(i = 0; i < 9; i++){
            free(m[i]);
        }
        free(m);
    }
    return 0;
}
