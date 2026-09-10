/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1110
Data        : 10/09/2026
Objetivo    : Qual a carta que sobra retirando do monte.
Dificuldade : Se acostumar com as funções da lista encadeada como ligar as funções na main.
Uso de IA   : Para realizar na main a remoção das cartas.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

//Declara a struct
typedef struct Node{
    int carta;
    struct Node* prox; 
} Node;

//Protótipos 
Node *criar_node(int valor);
void append(Node **head, int valor, int* tamanho);
int pop(Node **head, int* tamanho);

int main(){
    Node *head = NULL; //Cria a cabeça da lista
    int N, i;
    int tamanho = 0;//Verifica o tamanho

    //estabele o laço
    while(scanf("%d", &N) == 1 && N != 0){
        head = NULL;
        tamanho = 0;

        for(i = 1; i <= N; i++){
            append(&head, i, &tamanho);
        }

        printf("Discarded cards: ");
        int primeiro = 1; //O primeiro descarte sempre é 1

        while(tamanho >= 2){
            int descarte = pop(&head, &tamanho);

            //Começar o descarte com o 1
            if(primeiro){
                printf("%d", descarte);
                primeiro = 0;
            }
            else{
                printf(", %d", descarte);
            }

            int movida = pop(&head, &tamanho);
            append(&head, movida, &tamanho);
        }

        if(tamanho == 1){
            int ultima = pop(&head, &tamanho);
            printf("\nRemaining card: %d\n", ultima);
        }
    }

    free(head);

    return 0;
}


//Cria o novo nó
Node *criar_node(int valor){
    Node *novo_node = (Node *) malloc(sizeof(Node));

    if(novo_node != NULL){
        novo_node->carta = valor;
        novo_node->prox = NULL;
    }

    return novo_node;
}

//Adiciona os elementos
void append(Node **head, int valor, int* tamanho){
    Node *novo_node = criar_node(valor);

    if(novo_node == NULL){
        printf("Erro de memoria!\n");
        return;
    }

    //Caso a lista estiver vazia
    if(*head == NULL){
        *head = novo_node;
    }
    else{
        Node* temp = *head;

        while(temp->prox != NULL){
            temp = temp->prox;
        }
        temp->prox = novo_node; 
    }

    (*tamanho)++; 
}

//Remove o primeiro elemento
int pop(Node **head, int* tamanho){
    if(*head == NULL){
        printf("A lista esta vazia\n");
        return 0;
    }

    Node *temp = *head;
    int valor = temp->carta;
    *head = (*head)->prox;
    free(temp);
    (*tamanho)--;
    return valor;
}  
