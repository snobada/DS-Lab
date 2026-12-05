#include <stdio.h>
#include <limits.h>
#define MAX 20

int main(void)
{
    int n, src, dst, weight[MAX][MAX], used[MAX] = {0};
    int previous[MAX], path[MAX], length = 0;
    long long dist[MAX];

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    puts("Enter adjacency matrix (0 = no edge):");
    for (int i = 0; i < n; i++) {
        dist[i] = LLONG_MAX;
        previous[i] = -1;
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &weight[i][j]) != 1) return 1;
            if (weight[i][j] < 0) {
                puts("Negative edge weights are invalid");
                return 1;
            }
            if (j < i && weight[i][j] != weight[j][i]) {
                puts("Use an undirected graph");
                return 1;
            }
        }
    }

    printf("Enter source and destination: ");
    if (scanf("%d%d", &src, &dst) != 2 ||
        src < 0 || src >= n || dst < 0 || dst >= n) return 1;

    dist[src] = 0;
    for (int step = 0; step < n; step++) {
        int u = -1;
        for (int i = 0; i < n; i++)
            if (!used[i] && dist[i] != LLONG_MAX &&
                (u == -1 || dist[i] < dist[u])) u = i;
        if (u == -1 || u == dst) break;
        used[u] = 1;
        for (int v = 0; v < n; v++) {
            int w = weight[u][v];
            if (!used[v] && w > 0 && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                previous[v] = u;
            }
        }
    }

    if (dist[dst] == LLONG_MAX) {
        puts("No path exists");
        return 0;
    }
    for (int v = dst; v != -1; v = previous[v]) path[length++] = v;
    printf("Shortest path: ");
    for (int i = length - 1; i >= 0; i--)
        printf("%d%s", path[i], i > 0 ? " -> " : "\n");
    printf("Shortest distance: %lld\n", dist[dst]);
    return 0;
}
