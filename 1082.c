/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Eduardo Ribeiro de Oliveira
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 07/12/2026
Objetivo    : Identifica e ordena os componentes conexos de um grafo utilizando DFS.
Dificuldade : A construção da DFS por lista de adjacendia
Uso de IA   : Sim para a função DFS.
-------------------------------------------------------------------------- */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int vertice;
    struct Node *prox;
}Node;

typedef struct{
    Node *lista[26];
}Grafo;

void selection(int n, int *v);
void DFS(Grafo *g, int atual, int visitado[], int elemento[], int *quantidade);
void adicionar(Grafo *g, int origem, int destino);
void liberarGrafo(Grafo *g);

int main(){
    int C;
    scanf("%d", &C);
    int i, n = 1; 

    while(C--){
        int V, E, elemento[26];
        char v1, v2;
        int visitado[26] = {0}, componentes = 0;
        scanf("%d %d", &V, &E);

        Grafo *g = malloc(sizeof(Grafo));
        if(g == NULL) return 1;
        
        for(i = 0; i < 26; i++){
            g->lista[i] = NULL;
        }

        for(i = 0; i < E; i++){
            scanf(" %c %c", &v1, &v2);
            adicionar(g, v1 - 'a', v2- 'a');    
        }

        printf("Case #%d:\n", n++);

        for(i = 0; i < V; i++){
            if(!visitado[i]){
                componentes++;
                int quantidade = 0;
                DFS(g, i, visitado, elemento, &quantidade);
                selection(quantidade, elemento);
                for(int j = 0; j < quantidade; j++){
                    printf("%c,", elemento[j] + 'a');
                }
                printf("\n");
            }
        }
        printf("%d connected components\n\n", componentes);
        liberarGrafo(g);
    }

    return 0;
}

void adicionar(Grafo *g, int origem, int destino){
    Node *novo_dest = (Node *) malloc(sizeof(Node));
    if(novo_dest == NULL) return;

    novo_dest->vertice = destino;    
    novo_dest->prox = g->lista[origem];
    g->lista[origem] = novo_dest;

    Node *novo_orig = (Node *) malloc(sizeof(Node));
    if(novo_orig == NULL) return;
    
    novo_orig->vertice = origem;
    novo_orig->prox = g->lista[destino];
    g->lista[destino] = novo_orig;
}

void DFS(Grafo *g, int atual, int visitado[], int elemento[], int *quantidade){
    visitado[atual] = 1;
    elemento[*quantidade] = atual;
    (*quantidade)++;
    Node *aux = g->lista[atual];

    while(aux != NULL){
        if(!visitado[aux->vertice]){
            DFS(g, aux->vertice, visitado, elemento, quantidade);
        }

        aux = aux->prox;
    }
}

void selection(int n, int *v){
	int i, j, min, x;
	for(i = 0; i < n-1; i++){
		min = i;
		for(j = i+1; j < n; j++){
			if(v[j] < v[min]) min = j;
		}
		x = v[i]; v[i] = v[min]; v[min] = x;
	}
}

void liberarGrafo(Grafo *g){
    int i;
    Node *atual, *temp;

    for(i = 0; i < 26; i++){
        atual = g->lista[i];

        while(atual != NULL){
            temp = atual;
            atual = atual->prox;
            free(temp);
        }
    }

    free(g);
}
