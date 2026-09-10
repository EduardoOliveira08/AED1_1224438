/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1068
Data        : 10/09/2026
Objetivo    : Verificar se os parenteses das expressões estão fechados corretamente.
Dificuldade : Verficar o parenteses de fechamento e diminuir na pilha.
Uso de IA   : O uso de Ia foi na justamente na minha dificuldade e no uso do vetor da struct.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

//Guarda a pilha
typedef struct{
    char vetor[1005];
    int topo;
} Pilha; 

//Incrementa a pilha
int push(Pilha *pilha){
    //testa se a pilha está cheia 
    if(pilha->topo  < sizeof(pilha->vetor)){
        //empilha
        pilha->vetor[pilha->topo] = '('; //Adiciona o caractere '(' 
        pilha->topo++; // Incrementa o topo
        return 1;
    }
    else{
        return 0;     
    }
}

int pop(Pilha *pilha){
    //testa se a está vazia
    if(pilha->topo > 0){
        //desempilha
        pilha->topo--;
        return 1;
    }
    else{
        return 0;
    }
}

int main(){
    char expressao[1005]; //a string da expressao
    int i; 

    //recebe caracteres ate o final do arquivo
    while(fgets(expressao, sizeof(expressao), stdin) != NULL){
        //Declara uma pilha 
        Pilha *p;

        //aloca o ponteiro p na memoria dinamicamente 
        p = (Pilha *) malloc(sizeof(Pilha));
        if(p == NULL){
            return 1;
        }

        p->topo = 0;//inicializar o topo da pilha
        int erro = 0;//verifica se há erro

        for(i = 0; expressao[i] != '\0'; i++){
            if(expressao[i] == '\n'){
                expressao[i] = '\0';
                break;
            }
            
            if(expressao [i] == '('){
                push(p);
            }
            else if(expressao[i] == ')'){
                //desempilha, caso retornar 0 falhou
                if(pop(p) == 0){
                    erro = 1; //identifico o erro
                    break;//paro de desempilhar
                }
            }
        }
        
        //caso for umas das opções são incorretas
        if(erro == 1 || p->topo > 0){
            printf("incorrect\n");
        }
        else{
            printf("correct\n");
        }

        free(p);
    }

    return 0;
}
