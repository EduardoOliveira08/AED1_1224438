/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1080
Data        : 28/08/2026
Objetivo    : Um vetor de 100 posições, mostrar seu maior elemento e sua posição.
Dificuldade : Usar a alocação dinâmica e os ponteiros.
Uso de IA   : Não utilizei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int main(){
    int i, n = 100;
    int *vetor;

    vetor = (int *) malloc(n * sizeof(int));
    if (vetor == NULL){
        printf("Erro de alocação\n");
        return 1;
    }

    for(i = 0; i < n; i++){
        scanf("%d", &vetor[i]);
    }

    int maior = vetor[0];
    int posicao = NULL;
    for(i = 0; i < n; i++){
        if(vetor[i] > maior){
            maior = vetor[i];
            posicao = i ;
        }
    }

    printf("%d\n%d\n", maior, posicao + 1);

    free(vetor);
    vetor = NULL;

    return 0;
}
