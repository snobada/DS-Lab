
#include <stdio.h>
#define MAX 20

int n, graph[MAX][MAX], seen[MAX];

void dfs(int u)
{
    seen[u] = 1;
    printf("%d ", u);

    for (int v = 0; v < n; v++)
    {
        if (graph[u][v] == 1 && seen[v] == 0)
        {
            dfs(v);
        }
    }
}

int main()
{
    int start;

    printf("Enter number of vertices: ");
    scanf("%d", &n);

    if (n < 1 || n > MAX)
    {
        printf("Invalid number of vertices!\n");
        return 1;
    }

    printf("Enter adjacency matrix:\n");

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            scanf("%d", &graph[i][j]);

            if (graph[i][j] != 0 && graph[i][j] != 1)
            {
                printf("Invalid value! Only 0 and 1 allowed.\n");
                return 1;
            }
        }
    }

    printf("Enter starting vertex: ");
    scanf("%d", &start);

    if (start < 0 || start >= n)
    {
        printf("Invalid starting vertex!\n");
        return 1;
    }

    printf("DFS traversal: ");
    dfs(start);

    printf("\n");

    return 0;
}
