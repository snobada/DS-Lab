#include <stdio.h>
#include <stdlib.h>
#define MAX 20

typedef struct {
    int u, v, w;
} Edge;

int parent[MAX];

int find(int v)
{
    while (parent[v] != v) v = parent[v];
    return v;
}

int compare(const void *first, const void *second)
{
    const Edge *a = first, *b = second;
    if (a->w != b->w) return (a->w > b->w) - (a->w < b->w);
    if (a->u != b->u) return (a->u > b->u) - (a->u < b->u);
    return (a->v > b->v) - (a->v < b->v);
}

int main(void)
{
    int n, weight[MAX][MAX], count = 0, chosen = 0;
    Edge edges[MAX * (MAX - 1) / 2];
    long long total = 0;

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    puts("Enter adjacency matrix (0 = no edge):");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (scanf("%d", &weight[i][j]) != 1) return 1;

    for (int i = 0; i < n; i++) {
        parent[i] = i;
        for (int j = i + 1; j < n; j++) {
            if (weight[i][j] != weight[j][i]) {
                puts("Use an undirected graph");
                return 1;
            }
            if (weight[i][j] != 0)
                edges[count++] = (Edge){i, j, weight[i][j]};
        }
    }

    qsort(edges, count, sizeof edges[0], compare);

    puts("Chosen edges:");
    for (int i = 0; i < count && chosen < n - 1; i++) {
        Edge e = edges[i];
        int a = find(e.u), b = find(e.v);
        if (a == b) continue;
        parent[b] = a;
        chosen++;
        total += e.w;
        printf("%d - %d : %d\n", e.u, e.v, e.w);
    }
    if (chosen == n - 1) printf("Total cost: %lld\n", total);
    else puts("Disconnected graph");
    return 0;
}
