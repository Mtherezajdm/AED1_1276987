/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Maria Thereza Jardim
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 01/12/2026
Objetivo    : Imprimir todos os elementos conexos de um grafo separadamente, e depois imprimir a qnt de pedaços conectados
Dificuldade : Fazer a lógica do dfs integrado com o que o exercício quer (aonde cada for deveria estar)
Uso de IA   : Usei para acertar a lógica dos printf's
-------------------------------------------------------------------------- */

#include <stdio.h>
 
    void dfs(int adj[26][26], int visitado[26], int componente[26], int w) {
        visitado[w] = 1; // marca vértice como visitado
        componente[w] = 1; // colocar em ordem quais estão conectados para printar dpois
        for(int i = 0; i < 26; i++) {
            if(adj[w][i] == 1 && visitado[i] == 0) { //se têm lig e o vizinho nn foi visitado ainda
                dfs(adj, visitado, componente, i);
            }
        }
    }
 
 
int main() {
    int N, V, E;
    char letra1, letra2;
    
    scanf("%d", &N);
    for(int i = 0; i < N; i++) {
        scanf("%d %d", &V, &E);
        
        int adj[26][26] = {0};
        for(int j = 0; j < E; j++) {
            scanf(" %c %c", &letra1, &letra2);
            int x = letra1 - 'a'; // transforma caracteres do alfabeto em números (0-25)
            int y = letra2 - 'a';
            
            adj[x][y] = 1; // marca conexões
            adj[y][x] = 1;
        }
        
        int visitado[26] = {0};
        int componentes = 0;
        printf("Case #%d:\n", i+1);
        for(int w = 0; w < V; w++) { //percorre todo o vetor visitado
            if(visitado[w] == 0) { // se achar algum vértice não visitado
                componentes++; // aumenta o número de pedaços conectados
                int componente[26] = {0};
                
                dfs(adj, visitado, componente, w);
                
                for(int k = 0; k < V; k++) {
                    if(componente[k] == 1) {
                        printf("%c,", 'a' + k); // imprime em ordem os visitados nesse pedaço de conexão
                    }
                }
                printf("\n");
            }
        }
        printf("%d connected components\n\n", componentes);
        
        
    }
 
    return 0;
}