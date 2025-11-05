#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int graph[MAX][MAX], visited[MAX];
int nodes;

void dfs(int v, int removeNode) {
    visited[v] = 1;

    for(int i = 0; i < nodes; i++) {
        if(graph[v][i] == 1 && i != removeNode && visited[i] == 0)
            dfs(i, removeNode);
    }
}

int isDisconnectedAfterRemoval(int removeNode) {
    int start = (removeNode == 0) ? 1 : 0;

    for(int i = 0; i < nodes; i++)
        visited[i] = 0;

    dfs(start, removeNode);

    for(int i = 0; i < nodes; i++) {
        if(i != removeNode && visited[i] == 0)
            return 1; 
    }
    return 0; 
}

int main() {
    printf("Enter number of nodes in network: ");
    scanf("%d", &nodes);

    printf("Enter adjacency matrix:\n");
    for(int i = 0; i < nodes; i++)
        for(int j = 0; j < nodes; j++)
            scanf("%d", &graph[i][j]);

    printf("\nChecking for single node failure...\n");

    for(int i = 0; i < nodes; i++) {
        if(isDisconnectedAfterRemoval(i))
            printf("Node %d failure causes network disconnection.\n", i);
        else
            printf("Node %d failure does NOT affect network connectivity.\n", i);
    }

    return 0;
}
