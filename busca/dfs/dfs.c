/*
 * Busca em Profundidade (DFS - Depth-First Search) em Grafos
 * Referência: TBO - Aula 03 (Prof. Eduardo Zambon / R. Sedgewick)
 *
 * Explora o mais fundo possível antes de retroceder, usando recursão (pilha) e marcação de visitados.
 * Complexidade de Tempo: O(V + E) com lista de adjacência (O(V^2) com matriz).
 * Complexidade de Espaço: O(V) para pilha de recursão e vetor de marcação.
 */

#include <stdio.h>
#include <stdbool.h>

#define MAX_V 8

static void dfs_rec(int adj[MAX_V][MAX_V], int V, int u, bool *visited) {
    visited[u] = true;
    printf("%d ", u);

    for (int v = 0; v < V; v++) {
        if (adj[u][v] && !visited[v]) {
            dfs_rec(adj, V, v, visited);
        }
    }
}

static void dfs(int adj[MAX_V][MAX_V], int V, int start) {
    bool visited[MAX_V] = {false};
    printf("DFS a partir do no %d: ", start);
    dfs_rec(adj, V, start, visited);
    printf("\n");
}

static void add_edge(int adj[MAX_V][MAX_V], int u, int v) {
    adj[u][v] = 1;
    adj[v][u] = 1;
}

int main(void) {
    int adj[MAX_V][MAX_V] = {0};
    add_edge(adj, 0, 1); add_edge(adj, 0, 2); add_edge(adj, 0, 5);
    add_edge(adj, 0, 6); add_edge(adj, 0, 7); add_edge(adj, 1, 7);
    add_edge(adj, 2, 7); add_edge(adj, 3, 4); add_edge(adj, 3, 5);
    add_edge(adj, 4, 5); add_edge(adj, 4, 6); add_edge(adj, 4, 7);

    dfs(adj, MAX_V, 0);
    return 0;
}
