#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_NODES 20
#define MAX_NAME 20

typedef struct {
    char name[MAX_NAME];
    int index;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int adjMatrix[MAX_NODES][MAX_NODES];
    int nodeCount;
} Graph;

/* ----------------- Graph Functions ----------------- */

void initGraph(Graph* g) {
    g->nodeCount = 0;
    for(int i=0;i<MAX_NODES;i++)
        for(int j=0;j<MAX_NODES;j++)
            g->adjMatrix[i][j] = -1; // -1 indicates no edge
}

int addNode(Graph* g, char* name) {
    for(int i=0;i<g->nodeCount;i++)
        if(strcmp(g->nodes[i].name, name)==0)
            return g->nodes[i].index; // already exists
    int idx = g->nodeCount;
    strcpy(g->nodes[idx].name, name);
    g->nodes[idx].index = idx;
    g->nodeCount++;
    return idx;
}

void addEdge(Graph* g, char* from, char* to, int latency) {
    int i = addNode(g, from);
    int j = addNode(g, to);
    g->adjMatrix[i][j] = latency;
    g->adjMatrix[j][i] = latency; // bidirectional
}

int findNodeIndex(Graph* g, char* name) {
    for(int i=0;i<g->nodeCount;i++)
        if(strcmp(g->nodes[i].name, name)==0)
            return i;
    return -1;
}

/* ----------------- Dijkstra Algorithm ----------------- */

void dijkstra(Graph* g, int src, int dest) {
    int dist[MAX_NODES];
    int visited[MAX_NODES] = {0};
    int prev[MAX_NODES];

    for(int i=0;i<g->nodeCount;i++) {
        dist[i] = INT_MAX;
        prev[i] = -1;
    }

    dist[src] = 0;

    for(int count=0; count<g->nodeCount; count++) {
        // find minimum unvisited node
        int min = INT_MAX, u = -1;
        for(int i=0;i<g->nodeCount;i++) {
            if(!visited[i] && dist[i]<min) {
                min = dist[i];
                u = i;
            }
        }

        if(u == -1) break; // unreachable

        visited[u] = 1;

        // update neighbors
        for(int v=0; v<g->nodeCount; v++) {
            if(g->adjMatrix[u][v] != -1 && !visited[v]) {
                int alt = dist[u] + g->adjMatrix[u][v];
                if(alt < dist[v]) {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
        }
    }

    if(dist[dest] == INT_MAX) {
        printf("No path exists from %s to %s.\n", g->nodes[src].name, g->nodes[dest].name);
        return;
    }

    // print path by backtracking
    int path[MAX_NODES];
    int path_len = 0;
    int crawl = dest;
    while(crawl != -1) {
        path[path_len++] = crawl;
        crawl = prev[crawl];
    }

    printf("Optimal Path: ");
    for(int i=path_len-1;i>=0;i--) {
        printf("%s", g->nodes[path[i]].name);
        if(i>0) printf(" -> ");
    }
    printf("\nTotal Latency: %d\n", dist[dest]);
}

/* ----------------- Preload Network ----------------- */

void preloadNetwork(Graph* g) {
    addEdge(g, "S1", "S2", 8);
    addEdge(g, "S1", "S4", 20);
    addEdge(g, "S2", "S3", 7);
    addEdge(g, "S3", "S6", 12);
    addEdge(g, "S4", "S5", 4);
    addEdge(g, "S5", "S6", 6);
    addEdge(g, "S2", "X", 3);
    addEdge(g, "X", "S5", 5);
}

/* ----------------- Main ----------------- */

int main() {

    Graph g;
    initGraph(&g);
    preloadNetwork(&g);

    char source[MAX_NAME], dest[MAX_NAME];

    printf("Cloud Network Routing Simulator\n");
    printf("Enter source server: ");
    scanf("%s", source);
    printf("Enter destination server: ");
    scanf("%s", dest);

    int srcIdx = findNodeIndex(&g, source);
    int destIdx = findNodeIndex(&g, dest);

    if(srcIdx==-1) {
        printf("Source node '%s' not found.\n", source);
        return 1;
    }

    if(destIdx==-1) {
        printf("Destination node '%s' not found.\n", dest);
        return 1;
    }

    dijkstra(&g, srcIdx, destIdx);

    return 0;
}
