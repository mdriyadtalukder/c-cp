#include <bits/stdc++.h>
using namespace std;

// dfs(optimal)

void dfs(vector<vector<int>> &graph, int node, vector<int> &path, vector<vector<int>> &result)
{
    int target = graph.size() - 1;

    // Base case
    if (node == target)
    {
        result.push_back(path);
        return;
    }

    // Explore all neighbors
    for (int i = 0; i < graph[node].size(); i++)
    {
        // int neighbor = graph[node][i];

        path.push_back(graph[node][i]);

        dfs(graph, graph[node][i], path, result);

        path.pop_back(); // Backtracking
    }
}
vector<vector<int>> allPathsSourceTarget(vector<vector<int>> &graph)
{
    vector<vector<int>> result;
    vector<int> path = {0};

    dfs(graph, 0, path, result);

    return result;
}

// bfs

vector<vector<int>> allPathsSourceTarget(vector<vector<int>> &graph)
{
    vector<vector<int>> result;
    int target = graph.size() - 1;

    queue<vector<int>> q;
    q.push({0});

    while (!q.empty())
    {
        vector<int> path = q.front();
        q.pop();

        int lastNode = path.back();

        // Base case
        if (lastNode == target)
        {
            result.push_back(path);
            continue;
        }

        // Explore all neighbors
        for (int i = 0; i < graph[lastNode].size(); i++)
        {
            path.push_back(graph[lastNode][i]);

            q.push(path);

            path.pop_back(); // Backtracking
        }
    }

    return result;
}
