
#include <stdio.h>
#include "congestion.h"

#define N 7

extern int graph[N][N];

float getMultiplier(int vehicles)
{
    if (vehicles <= 1000)
        return 5.0;

    if (vehicles <= 3000)
        return 10.3;

    if (vehicles <= 6000)
        return 15.7;

    if (vehicles <= 10000)
        return 20.2;

    return 25.0;
}

void calculateCongestion(int path[], int pathLen)
{
    float totalTime = 0;

    printf("\n--- CONGESTION INFORMATION ---\n");

    for (int i = 0; i < pathLen - 1; i++)
    {
        int from = path[i];
        int to = path[i + 1];

        int vehicles;

        printf("Vehicles on road %d -> %d: ",
               from, to);

        scanf("%d", &vehicles);

        float multiplier = getMultiplier(vehicles);

        float time = graph[from][to] * multiplier;

        totalTime += time;

        printf("Travel time on road: %.1f minutes\n",
               time);
    }

    printf("\n--------------------------------\n");
    printf("Estimated travel time: %.1f minutes\n",
           totalTime);
    printf("--------------------------------\n");
}
