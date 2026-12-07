/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Maria Thereza Jardim
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 01/12/2026
Objetivo    : Alocar memória de um vetor de maneira dinâmica e imprimir da maneira correta
Dificuldade : Alocar memória de um vetor.
Uso de IA   : Não usei.
-------------------------------------------------------------------------- */


#include <stdio.h>
#include <stdlib.h>
 
int main() {
    int *X, num;
    
    X = (int *) malloc(10 * sizeof(int));
    if(X == NULL) {
        printf("Falha na alocação!");
        return 1;
    }
    
    for(int i = 0; i < 10; i++) {
        scanf("%d", &num);
        X[i] = num;
    }
    
    for(int i = 0; i < 10; i++) {
        if(X[i] > 0) {
            printf("X[%d] = %d\n", i, X[i]);
        }
        else {
            printf("X[%d] = 1\n", i);
        }
    }
    free(X);
 
    return 0;
}
