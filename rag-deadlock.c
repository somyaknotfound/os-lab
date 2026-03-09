#include <stdio.h>

#include <stdlib.h>
#include <string.h>


#define MAXP 10
#define MAXR 10
#define MAXN (MAXP + MAXR)


int P,R,N;
int adj[MAXN][MAXN];


int color[MAXN];
int cycle;


void dfs(int v) {
    if (cycle) {
        return;
    }
    color[v] = 1;
    for (int u = 0 ; u < N;u++) {
        if (!adj[v][u]) continue;
        if (color[u] == 1) {
            cycle = 1;
            return;
        }
        if (color[u] == 0) {
            dfs(u);
            if (cycle) return;
        }
    }
    color[v] = 2;
}

int has_cycle(void) {
    memset(color,0,sizeof color);
    cycle = 0;
    for (int i = 0 ; i < N && !cycle;i++) {
        if (color[i] == 0) dfs(i);
        return cycle;
    }
}

static inline const char * pname(int i) {
    static char buf[8];
    snprintf(buf,sizeof buf , "P%d" , i);
    return buf;
    
}

static inline const char *rname(int j) {
    static char buf[8];
    snprintf(buf , sizeof buf , "R%d" , j);
    return buf;
    
}




int main(void) {
    int alloc[MAXP][MAXR], req[MAXP][MAXR];

    /* ── banner ── */
    puts("╔══════════════════════════════════════════════════╗");
    puts("║   Resource Allocation Graph (RAG) Simulator      ║");
    puts("║   Deadlock Detection – Single-Instance Resources  ║");
    puts("╚══════════════════════════════════════════════════╝\n");

    /* ── input ── */
    printf("Enter number of processes  (max %d): ", MAXP); scanf("%d", &P);
    printf("Enter number of resources  (max %d): ", MAXR); scanf("%d", &R);
    N = P + R;

    /* allocation matrix */
    puts("\n=== Allocation Details ===");
    puts("(Enter 1 if resource Rj is allocated to process Pi, else 0)\n");
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++) {
            printf("  Is R%d allocated to P%d? (0/1): ", j, i);
            scanf("%d", &alloc[i][j]);
        }

    /* request matrix */
    puts("\n=== Request Details ===");
    puts("(Enter 1 if process Pi is requesting resource Rj, else 0)\n");
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++) {
            printf("  Does P%d request R%d? (0/1): ", i, j);
            scanf("%d", &req[i][j]);
        }

    /* ── build RAG ── */
    memset(adj, 0, sizeof adj);
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++) {
            if (alloc[i][j]) adj[P + j][i] = 1;   /* Rj → Pi */
            if (req[i][j])   adj[i][P + j] = 1;   /* Pi → Rj */
        }

    /* ── print matrices ── */
    puts("\n--- Allocation Matrix (row = Process, col = Resource) ---");
    printf("     ");
    for (int j = 0; j < R; j++) printf("R%-3d", j);
    puts("");
    for (int i = 0; i < P; i++) {
        printf("P%-4d", i);
        for (int j = 0; j < R; j++) printf("%-4d", alloc[i][j]);
        puts("");
    }

    puts("\n--- Request Matrix (row = Process, col = Resource) ---");
    printf("     ");
    for (int j = 0; j < R; j++) printf("R%-3d", j);
    puts("");
    for (int i = 0; i < P; i++) {
        printf("P%-4d", i);
        for (int j = 0; j < R; j++) printf("%-4d", req[i][j]);
        puts("");
    }

    /* ── print RAG edges ── */
    puts("\n╔══════════════════════════════════════╗");
    puts("║     Resource Allocation Graph (RAG)  ║");
    puts("╚══════════════════════════════════════╝\n");

    puts("--- Allocation Edges (Resource ──assigned──▶ Process) ---");
    int any = 0;
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            if (alloc[i][j]) { printf("  R%d ──assigned──▶ P%d\n", j, i); any=1; }
    if (!any) puts("  (none)");

    puts("\n--- Request Edges (Process ──requests──▶ Resource) ---");
    any = 0;
    for (int i = 0; i < P; i++)
        for (int j = 0; j < R; j++)
            if (req[i][j]) { printf("  P%d ──requests──▶ R%d\n", i, j); any=1; }
    if (!any) puts("  (none)");

    /* ── adjacency matrix ── */
    puts("\n--- RAG Adjacency Matrix ---");
    printf("        ");
    for (int i = 0; i < P; i++) printf("P%-5d", i);
    for (int j = 0; j < R; j++) printf("R%-5d", j);
    puts("");
    for (int i = 0; i < N; i++) {
        if (i < P) printf("P%-7d", i); else printf("R%-7d", i - P);
        for (int j = 0; j < N; j++) printf("%-6d", adj[i][j]);
        puts("");
    }

    /* ── deadlock detection ── */
    puts("\n══════════════════════════════════════════");
    puts("         DEADLOCK DETECTION RESULT");
    puts("══════════════════════════════════════════");

    if (has_cycle()) {
        puts("\n  ⚠  DEADLOCK DETECTED!");
        puts("     A cycle exists in the RAG.");
        puts("     Nodes involved in the cycle:");
        /* nodes still gray after DFS are on a back-edge cycle */
        memset(color, 0, sizeof color);
        cycle = 0;
        for (int i = 0; i < N && !cycle; i++)
            if (color[i] == 0) dfs(i);
        for (int i = 0; i < N; i++)
            if (color[i] == 1) {
                if (i < P) printf("       • P%d (Process)\n", i);
                else        printf("       • R%d (Resource)\n", i - P);
            }
    } else {
        puts("\n  ✔  NO DEADLOCK");
        puts("     No cycle found in the RAG.");
        puts("     The system is in a DEADLOCK-FREE (safe) state.");
    }
    puts("══════════════════════════════════════════\n");
    return 0;
}
