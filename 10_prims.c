#include <stdio.h>
#define MAX 20

int main(void)
{
    int n, start, weight[MAX][MAX], used[MAX] = {0};
    long long total = 0;

    printf("Enter number of vertices: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) return 1;
    puts("Enter adjacency matrix (0 = no edge):");
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (scanf("%d", &weight[i][j]) != 1) return 1;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (weight[i][j] != weight[j][i]) {
                puts("Use an undirected graph");
                return 1;
            }

    printf("Enter starting vertex: ");
    if (scanf("%d", &start) != 1 || start < 0 || start >= n) return 1;
    used[start] = 1;

    puts("Chosen edges:");
    for (int edges = 0; edges < n - 1; edges++) {
        int from = -1, to = -1, best = 0;
        for (int i = 0; i < n; i++) {
            if (!used[i]) continue;
            for (int j = 0; j < n; j++) {
                int w = weight[i][j];
                if (!used[j] && w != 0 && (to == -1 || w < best)) {
                    from = i;
                    to = j;
                    best = w;
                }
            }
        }
        if (to == -1) {
            puts("Disconnected graph");
            return 0;
        }
        used[to] = 1;
        total += best;
        printf("%d - %d : %d\n", from, to, best);
    }
    printf("Total cost: %lld\n", total);
    return 0;
}
