/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Maria Thereza Jardim
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 05/12/2026
Objetivo    : Imprimir da forma pósfixa tendo a infixa e a prefixa
Dificuldade : Aplicar a lógica da recursão para percorrer as subárvores
Uso de IA   : Usei para terminar minha função Posfixo
-------------------------------------------------------------------------- */


#include <stdio.h>
#include <string.h>

void Posfixo(char pre[], char in[], int inicio, int fim, int *indice) {
    if (inicio > fim) { // caso base: nn existe mais elemento
        return;
    }

    char raiz = pre[*indice]; // o prefixo da de primeira a nossa raiz
    (*indice)++;

    int pos = inicio; // procuramos raiz no percurso infixo
    while (in[pos] != raiz) {
        pos++;
    }

    Posfixo(pre, in, inicio, pos - 1, indice); // percorremos subárvore esquerda
    Posfixo(pre, in, pos + 1, fim, indice); // depois a subárvore direita
    printf("%c", raiz); // e por último, a raiz
}

int main() {
    char pre[27], in[27];
    int n;

    while (scanf("%s %s", pre, in) != EOF) { // lê até EOF
        n = strlen(pre);
        int indice = 0;

        Posfixo(pre, in, 0, n - 1, &indice);
        printf("\n");
    }
    return 0;
}