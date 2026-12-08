/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/<<numeroDoProblema>>
Data        : 07/12/2026
Objetivo    : Verifica se uma sequência de vagões é possível usando uma pilha.
Dificuldade : utilizar as funcoes para utilizar a logica de pilha para fazer o transporte dos vagoes
Uso de IA   : Uso que clareou a funcao peek, que fez sentido posteriormente
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node Node;

struct Node{
    int valor;
    Node *prox;
};

Node* criar_node(int valor);
void insere(Node **topo, int valor, int* tamanho);
int pop(Node **topo, int* tamanho);
int peek(Node *topo);

int main(){
    Node* pilha = NULL;

    int n, i;
    while(scanf("%d", &n) && n != 0){
        while(1){
            int tamanho = 0;
            int primeiro_vagao;
            scanf("%d", &primeiro_vagao);

            if(primeiro_vagao == 0){
                printf("\n");
                break;
            }

            int desejado[n];
            desejado[0] = primeiro_vagao;

            for(i = 1; i < n; i++){
                scanf("%d", &desejado[i]);
            }

            int chegando = 1;
            int possivel = 1;

            for(i = 0; i < n; i++){
                while(pilha == NULL || peek(pilha) != desejado[i] && chegando <= n){
                    insere(&pilha, chegando, &tamanho);
                    chegando++;
                }

                if(pilha != NULL && peek(pilha) == desejado[i]){
                    pop(&pilha, &tamanho);
                }else{
                    possivel = 0;
                    break;
                }
            }

            if(possivel == 1){
                printf("Yes\n");
            }
            else{
                printf("No\n");
            }

            while(pilha != NULL){
                pop(&pilha, &tamanho);
            }
        }
    }

    free(pilha);

    return 0;
}

Node* criar_node(int valor){
    Node* novo = (Node*) malloc(sizeof(Node));

    if(novo != NULL){
        novo->valor = valor;
        novo->prox = NULL;
    }

    return novo;
}

void insere(Node **topo, int valor, int* tamanho){
    Node *novo = criar_node(valor);
    if(novo == NULL){
        printf("Erro de alocacao!\n");
        return;
    }

    novo->valor = valor;
    novo->prox = *topo;
    *topo = novo;
    (*tamanho)++;
}

int pop(Node **topo, int* tamanho){
    if(*topo == NULL){
        printf("A pilha esta vazia!\n");
        return -1;
    }

    Node *aux = *topo;
    int valor = aux->valor;
    *topo = (*topo)->prox;
    free(aux);

    (*tamanho)--;
    return valor;
}

int peek(Node *topo){
    if(topo == NULL){
        printf("A pilha esta vazia!\n");
        return -1;
    }
    return topo->valor;
}
