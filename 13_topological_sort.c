#include <stdio.h>
#define MAX 20

int main(void)
{
    int n, graph[MAX][MAX], degree[MAX] = {0}, order[MAX];

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    puts("Enter adjacency matrix (0 or 1):");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &graph[i][j]) != 1) return 1;
            if (graph[i][j] != 0 && graph[i][j] != 1) return 1;
            degree[j] += graph[i][j];
        }
    }

    for (int k = 0; k < n; k++) {
        int u = 0;
        while (u < n && degree[u] != 0) u++;
        if (u == n) {
            puts("Graph has a cycle");
            return 0;
        }
        order[k] = u;
        degree[u] = -1;
        for (int v = 0; v < n; v++)
            if (graph[u][v]) degree[v]--;
    }

    puts("Topological order:");
    for (int i = 0; i < n; i++) printf("%d ", order[i]);
    puts("");
    return 0;
}
