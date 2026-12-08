/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1077
Data        : 07/12/2026
Objetivo    : Converte expressões matemáticas da notação infixa para pós-fixa utilizando uma pilha.
Dificuldade : Utilizar a ordem de precedencia para montar a expressao matematica
Uso de IA   : Usei para justamente a minha dificuldade.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define max 300

typedef struct Node{
    char op;
    struct Node *prox;
} Node;

//Protótipos de função 
Node *criar_node(char c);
void push(Node **topo, char c);
char pop(Node **topo);
int OrdemPrecedencia(char c);
int operando(char c);
int operador(char c);
char peek(Node *topo);

int main(){
    int n, i;
    scanf("%d", &n);

    while(n--){
        Node *topo = NULL;
        char exp[max];

        scanf(" %s", exp);
        for(i = 0; exp[i] != '\0'; i++){
            if(operando(exp[i])){
                printf("%c", exp[i]);
            }
            else if(exp[i] == '('){
                push(&topo, exp[i]);
            }
            else if(exp[i] == ')'){
                while(topo != NULL && peek(topo) != '('){
                    printf("%c", pop(&topo)); // Imprime quem estava entre parênteses
                }
                pop(&topo);
            }
            else if(operador(exp[i])){
                while(topo != NULL && peek(topo) != '(' && OrdemPrecedencia(peek(topo)) >= OrdemPrecedencia(exp[i])){
                    printf("%c",pop(&topo));
                }
                push(&topo, exp[i]); 
            }
        }

        while(topo != NULL){
            printf("%c", pop(&topo));
        }
        printf("\n");

    }

    return 0;
}

Node *criar_node(char c){
    Node *novo_node = (Node *) malloc(sizeof(Node));

    if(novo_node != NULL){
        novo_node->op =  c;
        novo_node->prox = NULL;
    }

    return novo_node;
}

void push(Node **topo, char c){
    Node *novo_node = criar_node(c);

    if(novo_node == NULL){
        printf("Erro de alocacao!\n");
        return;
    }

    novo_node->prox = *topo;
    *topo = novo_node;
}

char pop(Node **topo){
    if(*topo == NULL){
        return '\0';
    }

    Node *temp = *topo;
    char removido = temp->op;
    *topo = (*topo)->prox;
    free(temp);
    return removido;
}

int OrdemPrecedencia(char c){
    if(c == '+' || c == '-') return 1;
    if(c == '*' || c == '/') return 2;
    if(c == '^') return 3;
    return 0;
}

int operando(char c){
    if((c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9')){
            return 1;
        }
    return 0;
}

int operador(char c){
    if((c == '+' || c == '-' || c == '*' || c == '/' || c == '^')){
        return 1;
    }
    return 0;
}

char peek(Node *topo){
    if(topo != NULL) return topo->op;
    return '\0';
}
