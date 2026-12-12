
#include <stdio.h>
#include "dijkstra.h"

#define N 7
#define INF 9999

extern int graph[N][N];

void dijkstra(int start, int destination,
              int bestPath[], int *bestLen)
{
    int dist[N];
    int visited[N];
    int prev[N];

    for (int i = 0; i < N; i++)
    {
        dist[i] = INF;
        visited[i] = 0;
        prev[i] = -1;
    }

    dist[start] = 0;

    for (int count = 0; count < N; count++)
    {
        int u = -1;
        int min = INF;

        for (int i = 0; i < N; i++)
        {
            if (!visited[i] && dist[i] < min)
            {
                min = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        for (int v = 0; v < N; v++)
        {
            if (graph[u][v] > 0 && !visited[v])
            {
                int newDist = dist[u] + graph[u][v];

                if (newDist < dist[v])
                {
                    dist[v] = newDist;
                    prev[v] = u;
                }
            }
        }
    }

    if (dist[destination] == INF)
    {
        *bestLen = 0;
        printf("\nNo route exists between these junctions.\n");
        return;
    }

    int temp[N];
    int len = 0;
    int current = destination;

    while (current != -1)
    {
        temp[len++] = current;
        current = prev[current];
    }

    *bestLen = len;

    for (int i = 0; i < len; i++)
    {
        bestPath[i] = temp[len - 1 - i];
    }

    printf("\nBest Route from Dijkstra: ");

    for (int i = 0; i < *bestLen; i++)
    {
        printf("%d", bestPath[i]);

        if (i < *bestLen - 1)
            printf(" -> ");
    }

    printf("\nBase travel time: %d minutes\n",
           dist[destination]);
}
