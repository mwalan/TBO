/*
 * Busca em Largura (BFS - Breadth-First Search) em Grafos
 * Referência: TBO - Aula 03 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Explora o grafo camada por camada usando uma fila (queue) e um array de visitados.
 * Complexidade de Tempo: O(V + E) com lista de adjacência (O(V^2) com matriz).
 * Complexidade de Espaço: O(V) para fila e vetor de marcação.
 */

#include <stdio.h>
#include <stdbool.h>

#define MAX_V 8

static void bfs(int adj[MAX_V][MAX_V], int V, int start) {
    bool visited[MAX_V] = {false};
    int queue[MAX_V];
    int front = 0, rear = 0;

    visited[start] = true;
    queue[rear++] = start;

    printf("BFS a partir do no %d: ", start);
    while (front < rear) {
        int u = queue[front++];
        printf("%d ", u);

        for (int v = 0; v < V; v++) {
            if (adj[u][v] && !visited[v]) {
                visited[v] = true;
                queue[rear++] = v;
            }
        }
    }
    printf("\n");
}

static void add_edge(int adj[MAX_V][MAX_V], int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;
}

int main(void) {
    int adj[MAX_V][MAX_V] = {0};
    // Grafo de exemplo da Aula 03 (8 vértices: 0 a 7)
    add_edge(adj, 0, 1); add_edge(adj, 0, 2); add_edge(adj, 0, 5);
    add_edge(adj, 0, 6); add_edge(adj, 0, 7); add_edge(adj, 1, 7);
    add_edge(adj, 2, 7); add_edge(adj, 3, 4); add_edge(adj, 3, 5);
    add_edge(adj, 4, 5); add_edge(adj, 4, 6); add_edge(adj, 4, 7);

    bfs(adj, MAX_V, 0);
    return 0;
}
