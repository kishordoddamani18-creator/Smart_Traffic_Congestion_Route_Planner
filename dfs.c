#include <stdio.h>
#include "dfs.h"

#define N 7

extern int graph[N][N];

int visited[N];
int path[N];
int pathIndex = -1;

struct Node
{
    int vertex;
    int next;
};

struct Node stack[N];
int top = -1;

int routeCount = 0;

void push(int vertex)
{
    top++;

    stack[top].vertex = vertex;
    stack[top].next = 0;

    path[++pathIndex] = vertex;
    visited[vertex] = 1;
}

void pop()
{
    visited[stack[top].vertex] = 0;

    top--;
    pathIndex--;
}

int routeCost()
{
    int cost = 0;

    for (int i = 0; i < pathIndex; i++)
        cost += graph[path[i]][path[i + 1]];

    return cost;
}

void DFS(int start, int destination)
{
    push(start);

    while (top != -1)
    {
        int i = stack[top].vertex;

        if (i == destination)
        {   
            routeCount++;

            printf("Route %d: ", routeCount);

            for (int k = 0; k <= pathIndex; k++)
            {
                printf("%d", path[k]);

                if (k < pathIndex)
                    printf(" -> ");
            }

            printf("  Travel Time = %d minutes\n", routeCost());

            pop();
        }
        else if (stack[top].next < N)
        {
            int j = stack[top].next;
            stack[top].next++;

            if (graph[i][j] > 0 && !visited[j])
                push(j);
        }
        else
        {
            pop();
        }
    }
}