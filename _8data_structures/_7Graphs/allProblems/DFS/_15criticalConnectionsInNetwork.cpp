
#include <bits/stdc++.h>
using namespace std;

//dfs(optimal-->tarjan's algo)
int time;
vector<int> dt, low;

void dfs(int u, int parU, vector<vector<int>> &adj, vector<vector<int>> &cc)
{
    dt[u] = low[u] = ++time;

    for (int i = 0; i < adj[u].size(); i++)
    {
        int v = adj[u][i];

        if (dt[v] == -1) // not visited + not parent
        {
            dfs(v, u, adj, cc);

            // Update low
            low[u] = min(low[u], low[v]);

            // Bridge
            if (low[v] > dt[u])
            {
                cc.push_back({u, v});
            }
        }
        else if (v != parU) // visited+not parent.. parU is parent of u
        {
            low[u] = min(low[u], dt[v]);
        }
    }
}

vector<vector<int>> criticalConnections(int n, vector<vector<int>> &connections)
{
    // Adjacency list
    vector<vector<int>> adj(n);

    for (int i = 0; i < connections.size(); i++)
    {
        int u = connections[i][0];
        int v = connections[i][1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    time = 0;
    dt.resize(n, -1); // non visited will be -1
    low.resize(n);

    vector<vector<int>> bridges;

    for (int i = 0; i < n; i++)
    {
        if (dt[i] == -1)
        {
            dfs(i, -1, adj, bridges);
        }
    }

    return bridges;
}

// dfs (brute force)
void dfs(int u, vector<vector<int>> &adj, vector<int> &vis)
{
    vis[u] = 1;

    for (int i = 0; i < adj[u].size(); i++)
    {
        int v = adj[u][i];

        if (!vis[v])
        {
            dfs(v, adj, vis);
        }
    }
}

vector<vector<int>> criticalConnections(int n, vector<vector<int>> &connections)
{
    vector<vector<int>> adj(n);

    for (int i = 0; i < connections.size(); i++)
    {
        int u = connections[i][0];
        int v = connections[i][1];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Count original connected components
    vector<int> vis(n, 0);
    int original = 0;

    for (int i = 0; i < n; i++)
    {
        if (!vis[i])
        {
            original++;
            dfs(i, adj, vis);
        }
    }

    vector<vector<int>> bridges;

    // Remove each edge one by one
    for (int i = 0; i < connections.size(); i++)
    {
        int u = connections[i][0];
        int v = connections[i][1];

        // Remove edge u-v
        adj[u].erase(find(adj[u].begin(), adj[u].end(), v));
        adj[v].erase(find(adj[v].begin(), adj[v].end(), u));

        // Count components again
        vector<int> vis(n, 0);
        int cnt = 0;

        for (int j = 0; j < n; j++)
        {
            if (!vis[j])
            {
                cnt++;
                dfs(j, adj, vis);
            }
        }

        // Bridge condition
        if (cnt > original)
        {
            bridges.push_back({u, v});
        }

        // Restore edge
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    return bridges;
}