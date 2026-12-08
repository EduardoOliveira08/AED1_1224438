/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 07/12/2026
Objetivo    : Conta pares válidos de diamantes em uma expressão usando pilha.
Dificuldade : Não tive dificuldades.
Uso de IA   : Não usei.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    char vetor[1005];
    int topo;
}Pilha;

int push(Pilha *pilha){
    if(pilha->topo < sizeof(pilha->vetor)){
        pilha->vetor[pilha->topo] = '<';
        pilha->topo++;
        return 1;
    }
    else{
        return 0;
    }
}

int pop(Pilha *pilha){
    if(pilha->topo > 0){
        pilha->topo--;
        return 1;
    }
    else{
        return 0;
    }
}

int main(){
    int N;
    char expressao[1005];
    scanf("%d", &N);
    getchar();

    while(N--){
        Pilha *p;

        p = malloc(sizeof(Pilha));
        if(p == NULL){
            printf("Erro de alocacao!");
            return 1;
        }

        p->topo = 0;
        int cont = 0;

        fgets(expressao, sizeof(expressao), stdin);

        for(int i = 0; expressao[i] != '\0'; i++){
            if(expressao[i] == '\n'){
                expressao[i] = '\0';
                break;
            }

            if(expressao[i] == '<'){
                push(p);
            }
            else if(expressao[i] == '>'){
                if(pop(p) == 1){
                    cont++;
                }
            }
        }

        printf("%d\n", cont);
        free(p);
    }

    return 0;
}
