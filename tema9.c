#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_NODES 20
#define MAX_EDGES 100
#define INF       (INT_MAX / 2)

typedef struct { int u, v, w; } Edge;

typedef struct {
    int  adj[MAX_NODES][MAX_NODES];
    Edge edges[MAX_EDGES];
    int  n, m;
    char name[64];
} Graph;

void graph_init(Graph *g, int n, const char *name) {
    g->n = n; g->m = 0;
    strncpy(g->name, name, sizeof(g->name) - 1);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            g->adj[i][j] = (i == j) ? 0 : INF;
}

void add_undirected(Graph *g, int u, int v, int w) {
    if (g->adj[u][v] > w) g->adj[u][v] = w;
    if (g->adj[v][u] > w) g->adj[v][u] = w;
    g->edges[g->m].u = u; g->edges[g->m].v = v; g->edges[g->m].w = w; g->m++;
    g->edges[g->m].u = v; g->edges[g->m].v = u; g->edges[g->m].w = w; g->m++;
}

void add_directed(Graph *g, int u, int v, int w) {
    g->adj[u][v] = w;
    g->edges[g->m].u = u; g->edges[g->m].v = v; g->edges[g->m].w = w; g->m++;
}

static void print_path(int parent[], int src, int dst, int dist[], Graph *g) {
    if (dist[dst] == INF) {
        printf("  Nu exista drum de la %d la %d.\n", src, dst);
        return;
    }
    int path[MAX_NODES], len = 0, cur = dst;
    while (cur != -1) { path[len++] = cur; cur = parent[cur]; }

    printf("  Drum: ");
    for (int i = len - 1; i >= 0; i--) {
        printf("%d", path[i]);
        if (i > 0) printf(" -> ");
    }
    printf("\n  Muchii:\n");
    for (int i = len - 1; i > 0; i--) {
        int a = path[i], b = path[i - 1], cost = INF;
        for (int e = 0; e < g->m; e++)
            if (g->edges[e].u == a && g->edges[e].v == b) { cost = g->edges[e].w; break; }
        printf("    %2d -> %2d  cost = %d\n", a, b, cost);
    }
    printf("  Cost total: %d\n", dist[dst]);
}

/* a) Dijkstra - O(V^2), doar costuri nenegative */
void dijkstra(Graph *g, int src, int dst) {
    int dist[MAX_NODES], parent[MAX_NODES], visited[MAX_NODES];
    for (int i = 0; i < g->n; i++) { dist[i] = INF; parent[i] = -1; visited[i] = 0; }
    dist[src] = 0;

    for (int iter = 0; iter < g->n - 1; iter++) {
        int C = -1;
        for (int i = 0; i < g->n; i++)
            if (!visited[i] && (C == -1 || dist[i] < dist[C])) C = i;
        if (C == -1 || dist[C] == INF) break;
        visited[C] = 1;
        for (int V = 0; V < g->n; V++) {
            if (!visited[V] && g->adj[C][V] != INF) {
                long long nc = (long long)dist[C] + g->adj[C][V];
                if (nc < dist[V]) { dist[V] = (int)nc; parent[V] = C; }
            }
        }
    }

    printf("\n--- DIJKSTRA | %s | %d -> %d ---\n", g->name, src, dst);
    print_path(parent, src, dst, dist, g);
}

/* b) Bellman-Ford - O(V*E), suporta costuri negative */
void bellman_ford(Graph *g, int src, int dst) {
    int dist[MAX_NODES], parent[MAX_NODES];
    for (int i = 0; i < g->n; i++) { dist[i] = INF; parent[i] = -1; }
    dist[src] = 0;

    for (int iter = 0; iter < g->n - 1; iter++) {
        int updated = 0;
        for (int e = 0; e < g->m; e++) {
            int u = g->edges[e].u, v = g->edges[e].v, w = g->edges[e].w;
            if (dist[u] != INF && (long long)dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w; parent[v] = u; updated = 1;
            }
        }
        if (!updated) break;
    }

    int neg_cycle = 0;
    for (int e = 0; e < g->m; e++) {
        int u = g->edges[e].u, v = g->edges[e].v, w = g->edges[e].w;
        if (dist[u] != INF && (long long)dist[u] + w < dist[v]) { neg_cycle = 1; break; }
    }

    printf("\n--- BELLMAN-FORD | %s | %d -> %d ---\n", g->name, src, dst);
    if (neg_cycle) { printf("  Ciclu negativ detectat!\n"); return; }
    print_path(parent, src, dst, dist, g);
}

void print_edges(Graph *g) {
    int printed[MAX_EDGES] = {0};
    printf("\n%s:\n", g->name);
    for (int e = 0; e < g->m; e++) {
        if (printed[e]) continue;
        int u = g->edges[e].u, v = g->edges[e].v, w = g->edges[e].w;
        if (strstr(g->name, "Vechi"))
            for (int f = e + 1; f < g->m; f++)
                if (g->edges[f].u == v && g->edges[f].v == u) { printed[f] = 1; break; }
        printf("  %2d -- %2d  cost = %d\n", u, v, w);
    }
}

int main(void) {
    Graph G_old;
    graph_init(&G_old, 15, "Graf Vechi");
    int old_data[][3] = {
        {0,1,10},{1,2,5},{2,3,12},{3,4,7},{4,5,3},{5,6,8},
        {6,7,15},{7,8,2},{8,9,6},{9,10,11},{10,11,4},{11,12,9},
        {12,13,1},{13,14,13},{14,0,14},{0,5,20},{2,7,18},{5,10,10}
    };
    for (int i = 0; i < (int)(sizeof(old_data)/sizeof(old_data[0])); i++)
        add_undirected(&G_old, old_data[i][0], old_data[i][1], old_data[i][2]);

    Graph G_new;
    graph_init(&G_new, 15, "Graf Nou");
    int new_data[][3] = {
        {0,1,6},{0,2,4},{1,3,3},{1,4,-2},{2,4,5},{2,5,8},
        {3,6,7},{4,6,-1},{4,7,4},{5,7,2},{5,8,6},{6,9,3},
        {7,9,-3},{7,10,5},{8,10,4},{8,11,7},{9,12,2},{10,12,-2},
        {10,13,6},{11,13,3},{12,14,5},{13,14,2}
    };
    for (int i = 0; i < (int)(sizeof(new_data)/sizeof(new_data[0])); i++)
        add_directed(&G_new, new_data[i][0], new_data[i][1], new_data[i][2]);

    print_edges(&G_old);
    print_edges(&G_new);

    printf("\n=== PUNCT A: DIJKSTRA ===\n");
    dijkstra(&G_old, 0, 12);

    printf("\n=== PUNCT B: BELLMAN-FORD ===\n");
    bellman_ford(&G_old, 0, 12);
    bellman_ford(&G_new, 0, 14);

    return 0;
}
