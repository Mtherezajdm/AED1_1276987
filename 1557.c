/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Maria Thereza Jardim
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 02/12/2026
Objetivo    : Fazer matriz c/ alocação dinâmica e printar ela corretamente (tem umas regrinhas especificas)
Dificuldade : Acertar as regrinhas específicas para imprimir.
Uso de IA   : Para acertar os espaços na hora da impressão.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main() {
    int v, **M, maior, T;

    scanf("%d", &v);
    while (v != 0) {

        M = (int **) malloc(v * sizeof(int *));
        if(M == NULL) {
            printf("Erro ao alocar memória!");
            return 1;
        }
        
        for (int i = 0; i < v; i++){
            M[i] = (int *) malloc(v * sizeof(int));
            if(M[i] == NULL) {
                printf("Erro ao alocar memória!");
                return 1;
            }
        }

        M[0][0] = 1;
        maior = 1;

        for (int i = 0; i < v; i++) {
            for (int j = 0; j < v; j++) {
                M[i][j] = 1;
                for (int k = 0; k < i + j; k++)
                    M[i][j] *= 2;

                if (M[i][j] > maior)
                    maior = M[i][j];
            }
        }

        T = 0;//para descobrir o maior número de dígitos do elemento da M
        int aux = maior;

        while (aux > 0) {
            T++;
            aux /= 10;
        }
        
        for (int i = 0; i < v; i++) {
            for (int j = 0; j < v; j++) {
                if (j > 0)
                    printf(" ");

                printf("%*d", T, M[i][j]);
            }
            printf("\n");
        }
        printf("\n");
        
        for (int i = 0; i < v; i++) {
            free(M[i]);
        }
        free(M);

        scanf("%d", &v);
    }

    return 0;
}