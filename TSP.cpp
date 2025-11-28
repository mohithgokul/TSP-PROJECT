#include <iostream>
#include <limits.h>
#include <string>

using namespace std;

int n;
string city[20];             // city names
int dist[20][20];            // distance matrix
int visited[20];
int bestCost = INT_MAX;
string bestPath[20];

// Temporary path for backtracking
string currPath[20];

void tsp(int pos, int count, int cost)
{
    // ---- Pruning (branch-and-bound) ----
    if (cost >= bestCost) 
        return;

    if (count == n) {
        // Return to start city
        cost += dist[pos][0];

        if (cost < bestCost) {
            bestCost = cost;

            for (int i = 0; i < n; i++)
                bestPath[i] = currPath[i];
            bestPath[n] = city[0];  // complete cycle
        }
        return;
    }

    for (int i = 0; i < n; i++)
    {
        if (!visited[i] && dist[pos][i] != 0)
        {
            visited[i] = 1;
            currPath[count] = city[i];

            tsp(i, count + 1, cost + dist[pos][i]);

            visited[i] = 0; // backtrack
        }
    }
}

int main()
{
    cout << "Enter number of cities: ";
    cin >> n;

    // Input city names
    cout << "\n--- Enter City Names ---\n";
    for (int i = 0; i < n; i++) {
        cout << "City " << i + 1 << ": ";
        cin >> city[i];
    }

    // Input distances
    cout << "\n--- Enter Distance Between Cities ---\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j) {
                dist[i][j] = 0;
                continue;
            }

            cout << "Distance from " << city[i]
                 << " to " << city[j] << ": ";
            cin >> dist[i][j];
        }
    }
    // Initialize
    for(int i=0; i<n; i++)
        visited[i]=0;//initializing visited[] array to 0
    
    visited[0] = 1; // start from city 0
    currPath[0] = city[0];

    // Run TSP
    tsp(0, 1, 0);

    // Output result
    cout << "\n==============================\n";
    cout << "Lowest Cost TSP Tour\n";
    cout << "==============================\n";

    for (int i = 0; i <= n; i++)
    {
        cout << bestPath[i];
        if (i < n) cout << " -> ";
    }
    cout << "\n\nTotal Minimum Cost = " << bestCost << "\n";

    return 0;
}
