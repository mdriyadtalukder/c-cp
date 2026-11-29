#include <bits/stdc++.h>
using namespace std;

// brute force
int numRescueBoats(vector<int> &people, int limit)
{
    sort(people.begin(), people.end());

    int c = 0;
    vector<bool> vis(people.size(), false);

    for (int i = 0; i < people.size(); i++)
    {
        if (vis[i])
            continue;

        vis[i] = true;
        c++;

        for (int j = people.size() - 1; j > i; j--)
        {
            if (!vis[j] && people[i] + people[j] <= limit)
            {
                vis[j] = true;
                break;
            }
        }
    }

    return c;
}

// optimal
int numRescueBoats(vector<int> &people, int limit)
{
    // Sort to enable greedy pairing of lightest with heaviest
    sort(people.begin(), people.end());
    int light = 0, heavy = people.size() - 1;
    int boats = 0;

    while (light <= heavy)
    {
        // Check if lightest and heaviest can share a boat
        if (people[light] + people[heavy] <= limit)
        {
            light++;
        }
        // Heaviest always gets on this boat
        heavy--;
        boats++;
    }
    return boats;
}