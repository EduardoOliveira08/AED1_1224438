/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 07/12/2026
Objetivo    : Substitui valores menores que 1 por 1 em um vetor.
Dificuldade : Não teve dificuldades.
Uso de IA   : Não usei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
    int *vet = (int*)malloc(10 * sizeof(int));
    if(vet == NULL) return 1;

    for(int i = 0; i < 10; i++){
        scanf("%d", vet + i);

        if(*(vet + i) < 1){
            *(vet + i) = 1;
        }
    }

    for(int i = 0; i < 10; i++){
        printf("X[%d] = %d\n", i, *(vet + i));
    }

    free(vet);
    return 0;
}
