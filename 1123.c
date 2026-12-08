/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Maria Thereza Jardim
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 06/12/2026
Objetivo    : Encontrar o menor custo total de pedágios para o veículo sair
            da cidade onde foi consertado (K) e chegar ao destino (C-1),
            respeitando a rota obrigatória da transportadora.
Dificuldade : Entender como adaptar o Dijkstra à restrição da rota obrigatória
            (pq o veículo tem 2 comportamentos diferentes).
Uso de IA   : Aplicar o Dijkstra corretamente.
-------------------------------------------------------------------------- */

#include <stdio.h>
#define MAX 250
#define INF 1000000000

void Dijkstra(int grafo[MAX][MAX], int n, int c, int k, int dist[]) { // executa dijkstra considerando só cidades fora da rota

    int visitado[MAX];

    for (int i = 0; i < n; i++) { // inicializa distancias e visitados
        dist[i] = INF;
        visitado[i] = 0;
    }
    dist[k] = 0;

    for (int i = 0; i < n - c; i++) { // executa o algoritmo
        int menor = INF;
        int u = -1;

        for (int j = c; j < n; j++) { // encontra a cidade não visitada c/ menor distância
            if (visitado[j] == 0 && dist[j] < menor) {
                menor = dist[j];
                u = j;
            }
        }

        if (u == -1) { // se não existe mais cidade alcançável, termina
            break;
        }
        visitado[u] = 1;

        for (int v = c; v < n; v++) { // atualiza distâncias dos vizinhos

            if (grafo[u][v] != INF && visitado[v] == 0) {
                if (dist[u] + grafo[u][v] < dist[v]) {
                    dist[v] = dist[u] + grafo[u][v];
                }
            }
        }
    }
}

int main() {
    int N, M, C, K;
    int grafo[MAX][MAX];

    while (scanf("%d %d %d %d", &N, &M, &C, &K) == 4) {
        if (N == 0 && M == 0 && C == 0 && K == 0) { // Encerra quando todos os valores forem zero
            break;
        }

        for (int i = 0; i < N; i++) { // Inicializa a matriz de adjacência
            for (int j = 0; j < N; j++) {
                if (i == j) {
                    grafo[i][j] = 0;
                }
                else {
                    grafo[i][j] = INF;
                }
            }
        }

        for (int i = 0; i < M; i++) { // le entradas e seus custos
            int u, v, p;
            scanf("%d %d %d", &u, &v, &p);

            grafo[u][v] = p;
            grafo[v][u] = p;
        }

        int dist[MAX];

        Dijkstra(grafo, N, C, K, dist); // calcula menores distancias fora da rota

        int sufixo[MAX]; // calcula o custo restante da rota de serviço
        sufixo[C - 1] = 0;
        for (int i = C - 2; i >= 0; i--) {
            sufixo[i] = sufixo[i + 1] + grafo[i][i + 1];
        }

        int resposta = INF; // procura o menor custo p chegar ao destino
        for (int i = 0; i < C; i++) {
            for (int j = C; j < N; j++) {
                if (dist[j] != INF && grafo[j][i] != INF) {

                    int custo = dist[j] + grafo[j][i] + sufixo[i];
                    if (custo < resposta) {
                        resposta = custo;
                    }
                }
            }
        }
        printf("%d\n", resposta);
    }
    return 0;
}