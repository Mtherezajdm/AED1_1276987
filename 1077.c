/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Maria Thereza Jardim
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1077
Data        : 26/09/2026
Objetivo    : Programa que converta uma expressão na forma infixa
            (como usualmente conhecemos) para uma expressão na forma posfixa.
Dificuldade : Aplicar a prioridade (que é fácil de encontrar) na lógica do exercício
Uso de IA   : Para conhecer e usar essa biblioteca que identifica caracteres
-------------------------------------------------------------------------- */



#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct cel {
    char item;
    struct cel *prox;
} Cel;

Cel *CriaPilha(void) {
    return NULL;
}

Cel *Empilha(Cel *p, char x) { // insere no inicio da pilha
    Cel *nova = (Cel *) malloc(sizeof(Cel));
    if (nova == NULL) {
        exit(1);
    }

    nova->item = x;
    nova->prox = p;
    return nova;
}

Cel *Desempilha(Cel *p) { // tira o primeiro elemento (do topo da pilha)
    Cel *aux = p;
    p = p->prox;
    free(aux);

    return p;
}

int Prioridade(char x) { // verifica prioridade dos operadores primeiro
    if (x == '^') {
        return 3;
    }
    if (x == '*' || x == '/') {
        return 2;
    }
    if (x == '+' || x == '-') {
        return 1;
    }
    return 0;
}

int main() {
    int N;
    char exp[305], pos[305];

    scanf("%d", &N);
    while (N--) {
        scanf("%s", exp);

        Cel *p = CriaPilha();
        int j = 0;

        for (int i = 0; exp[i] != '\0'; i++) {

            if (isalnum((unsigned char)exp[i])) { // se for letra ou número, vai p saída
                pos[j] = exp[i];
                j++;
            }

            else if (exp[i] == '(') { // se for parenteses abrindo, empilha
                p = Empilha(p, exp[i]);
            }

            else if (exp[i] == ')') { // se for parentese fechando, desempilha até encontrar onde ele abriu
                while (p != NULL && p->item != '(') {
                    pos[j] = p->item;
                    j++;
                    p = Desempilha(p);
                }

                if (p != NULL) {
                    p = Desempilha(p);
                }
            }

            else { // se for operador
                while (p != NULL && p->item != '(' &&
                       (Prioridade(p->item) > Prioridade(exp[i]) ||
                       (Prioridade(p->item) == Prioridade(exp[i]) &&
                       exp[i] != '^'))) {

                    pos[j] = p->item;
                    j++;
                    p = Desempilha(p);
                }
                p = Empilha(p, exp[i]);
            }
        }

        while (p != NULL) { // desempilha os operadores que sobraram
            pos[j] = p->item;
            j++;
            p = Desempilha(p);
        }

        pos[j] = '\0';
        printf("%s\n", pos);
    }
    return 0;
}
