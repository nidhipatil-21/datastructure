#include <stdio.h>
#include <stdlib.h>

#define MAX 20

int adj[MAX][MAX];
int visited[MAX];
int V;

int isCyclicUtil(int v, int parent) {
    visited[v] = 1;
    for (int i = 0; i < V; i++) {
        if (adj[v][i]) {
            if (!visited[i]) {
                if (isCyclicUtil(i, v))
                    return 1;
            } else if (i != parent)
                return 1;
        }
    }
    return 0;
}

int isCyclic() {
    for (int i = 0; i < V; i++)
        visited[i] = 0;

    for (int u = 0; u < V; u++) {
        if (!visited[u]) {
            if (isCyclicUtil(u, -1))
                return 1;
        }
    }
    return 0;
}

void readFromFile() {
    FILE *fp;
    char filename[100];
    int edges, u, v;

    printf("Enter filename: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    fscanf(fp, "%d %d", &V, &edges);
    printf("\nRead from file: %d vertices, %d edges\n", V, edges);

    for (int i = 0; i < V; i++)
        for (int j = 0; j < V; j++)
            adj[i][j] = 0;

    for (int i = 0; i < edges; i++) {
        fscanf(fp, "%d %d", &u, &v);
        printf("Edge: %d - %d\n", u, v);
        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    fclose(fp);
}

int main() {
    int choice;

    printf("\nChoose input method:\n");
    printf("1. From File\n");
    printf("2. From Adjacency List\n");
    printf("3. From Adjacency Matrix\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    if (choice == 1)
        readFromFile();
    else {
        printf("Enter number of vertices: ");
        scanf("%d", &V);
    }

    printf("\nAdjacency Matrix:\n");
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            printf("%d ", adj[i][j]);
        }
        printf("\n");
    }

    if (isCyclic())
        printf("\n✅ Cycle detected in the graph!\n");
    else
        printf("\n❌ No cycle found in the graph.\n");

    return 0;
}
