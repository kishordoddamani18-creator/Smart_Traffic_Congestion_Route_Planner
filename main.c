#include <stdio.h>

#include "dfs.h"
#include "dijkstra.h"
#include "congestion.h"

#define N 7

int graph[N][N] =
{
    {0,3,2,0,0,0,0},
    {3,0,4,3,3,0,8},
    {2,4,0,0,0,0,0},
    {0,3,0,0,0,0,0},
    {0,3,0,0,0,8,9},
    {0,0,0,0,8,0,0},
    {0,8,0,0,9,0,0}
};

int main()
{
    int start, destination;

    int bestPath[N];
    int bestLen;

    printf("Enter starting point (0-%d): ", N - 1);
    scanf("%d", &start);

    printf("Enter destination (0-%d): ", N - 1);
    scanf("%d", &destination);

    if (start < 0 || start >= N ||
        destination < 0 || destination >= N)
    {
        printf("Invalid node.\n");
        return 0;
    }

    printf("\n--- ALL POSSIBLE ROUTES ---\n");

    DFS(start, destination);

    dijkstra(start, destination,
             bestPath, &bestLen);

    if (bestLen == 0)
    {
        printf("No route found.\n");
        return 0;
    }

    calculateCongestion(bestPath, bestLen);

    return 0;
}