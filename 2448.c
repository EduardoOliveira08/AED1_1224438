/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/2448
Data        : 07/12/2026
Objetivo    : Calcula a distância total percorrida entre elementos de um vetor ordenado..
Dificuldade : Fazer a busca numa forma iterativa
Uso de IA   : Nesse código não usei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

int busca(int v[], int tamanho, int chave);

int main(){
    int N, M, i;
    scanf("%d %d", &N, &M);
    
    int v[N], e[M];
    for(i = 0; i < N; i++){
        scanf("%d", &v[i]);
    }

    for(i = 0; i < M; i++){
        scanf("%d", &e[i]);
    }

    int posicao_atual = 0;
    int soma = 0; 

    for(i = 0; i < M; i++){
        int nova_posicao = busca(v, N, e[i]); 
        soma += abs(nova_posicao - posicao_atual);
        posicao_atual = nova_posicao;
    }

    printf("%d\n", soma);
}

int busca(int v[], int tamanho, int chave){
    int inicio = 0;
    int fim = tamanho - 1;

    while(inicio <= fim){
        int meio = inicio + (fim - inicio)/2;
        
        if(v[meio] == chave){
            return meio;
        } else if(v[meio] > chave){
            fim = meio - 1;
        } else {
            inicio = meio + 1;
        }
    }

    return -1;
}
