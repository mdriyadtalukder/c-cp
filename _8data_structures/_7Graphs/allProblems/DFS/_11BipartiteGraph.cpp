#include <bits/stdc++.h>
using namespace std;

// dfs
bool checkBip(int node, vector<vector<int>> &graph, vector<int> &color)
{
    // look at each neighbour
    for (int j = 0; j < graph[node].size(); j++)
    {
        // color is not assigned
        if (color[graph[node][j]] == -1)
        {
            color[graph[node][j]] = (color[node] + 1) % 2;

            if (!checkBip(graph[node][j], graph, color))
                return 0;
        }
        // color is already assigned
        else
        {
            if (color[node] == color[graph[node][j]]) // current node and its adjacent neighbour have the same color or not
                return 0;
        }
    }
    return 1;
}

bool isBipartite(vector<vector<int>> &graph)
{
    int V = graph.size();
    vector<int> color(V, -1);

    for (int i = 0; i < V; i++)
    {
        if (color[i] == -1)
        {
            color[i] = 0;

            if (!checkBip(i, graph, color))
                return 0;
        }
    }
    return 1;
}

// bfs
class Solution
{
public:
    bool isBipartite(vector<vector<int>> &graph)
    {
        int V = graph.size();

        vector<int> color(V, -1);
        queue<int> q;

        for (int i = 0; i < V; i++)
        {
            if (color[i] == -1)
            {
                q.push(i);
                color[i] = 0;

                while (!q.empty())
                {
                    int node = q.front();
                    q.pop();

                    for (int j = 0; j < graph[node].size(); j++)
                    {
                        // color not assigned
                        if (color[graph[node][j]] == -1)
                        {
                            color[graph[node][j]] = (color[node] + 1) % 2;
                            q.push(graph[node][j]);
                        }
                        // color already assigned
                        else
                        {
                            if (color[node] == color[graph[node][j]])
                            {
                                return 0;
                            }
                        }
                    }
                }
            }
        }
        return 1;
    }
};