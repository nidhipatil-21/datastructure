#include <stdio.h>
#define MAX 10

int adj[MAX][MAX];
int visited[MAX];
int n;


void dfs(int v, int removed) {
    visited[v] = 1;
    for (int i = 0; i < n; i++) {
        
        if (i == removed) continue;
        if (adj[v][i] == 1 && visited[i] == 0)
            dfs(i, removed);
    }
}

int main() {
    printf("Enter number of nodes: ");
    scanf("%d", &n);

    printf("Enter adjacency matrix (%dx%d):\n", n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &adj[i][j]);

    printf("\nChecking single node failure...\n");

    for (int removed = 0; removed < n; removed++) {
        for (int i = 0; i < n; i++)
            visited[i] = 0;

        
        int start = (removed == 0) ? 1 : 0;

        dfs(start, removed);

        int connected = 1;
        for (int i = 0; i < n; i++) {
            if (i == removed) continue;
            if (visited[i] == 0) {
                connected = 0;
                break;
            }
        }

        if (connected)
            printf("Removing node %d: Network is still connected\n", removed);
        else
            printf("Removing node %d: Network becomes disconnected\n", removed);
    }

    return 0;
}

