/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Maria Thereza Jardim
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 02/12/2026
Objetivo    : Identificar a quantidade de movimentos de caneta que devem ser
            feitos para desenhar o labirinto do caso de teste.
Dificuldade : Fazer a lógica dos movimentos no final
Uso de IA   : Para arrumar lógica das duas funções e para descobrir o while(T--) - eu nao conhecia antes
-------------------------------------------------------------------------- */


#include <stdio.h>

int pai[50];

int encontra(int x) {
    if (pai[x] != x)
        pai[x] = encontra(pai[x]);
    return pai[x];
}

int unir(int a, int b) {
    a = encontra(a);
    b = encontra(b);

    if (a != b) {
        pai[a] = b;
        return 1;
    }
    return 0;
}

int main() {
    int T, N, V, A, u, v;
    scanf("%d", &T);

    while (T--) {
        scanf("%d", &N);
        scanf("%d %d", &V, &A);

        for (int i = 0; i < V; i++) {
            pai[i] = i;
        }
        int arestas = 0;

        for (int i = 0; i < A; i++) {
            scanf("%d %d", &u, &v);
            if (unir(u, v))
                arestas++;
        }

        printf("%d\n", 2 * arestas);
    }
    return 0;
}