
#include <bits/stdc++.h>
using namespace std;

// dfs(optimal)
int result;

int DFS(unordered_map<int, vector<int>> &adj, int curr,
        int parent, string &s)
{

    int longest = 0;
    int second_longest = 0;

    for (int &child : adj[curr])
    {

        if (child == parent)
            continue;

        int child_longest_length = DFS(adj, child, curr, s);

        if (s[child] == s[curr])
            continue;

        if (child_longest_length > second_longest)
            second_longest = child_longest_length;

        if (second_longest > longest)
            swap(longest, second_longest);
    }

    int longest_path = max(longest, second_longest) + 1;

    int current_node_only = 1;

    int path_through_current = longest + second_longest + 1;

    result = max({result, path_through_current,
                  longest_path, current_node_only});

    return max(longest_path, current_node_only);
}

int longestPath(vector<int> &parent, string s)
{

    int n = parent.size();
    result = 0;

    unordered_map<int, vector<int>> adj;

    for (int i = 1; i < n; i++)
    {

        int u = i;
        int v = parent[i];

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    DFS(adj, 0, -1, s);

    return result;
}
// dfs(brute force)

int longestPath(vector<int> &parent, string s)
{
    int n = parent.size();
    vector<vector<int>> adj(n);
    for (int i = 1; i < n; i++)
    {
        adj[parent[i]].push_back(i);
        adj[i].push_back(parent[i]);
    }
    int maxLen = 1;

    // DFS from a given starting node
    function<void(int, int, int)> dfs = [&](int node, int prev, int pathLen)
    {
        maxLen = max(maxLen, pathLen);
        for (int neighbor : adj[node])
        {
            if (neighbor != prev && s[neighbor] != s[node])
            {
                dfs(neighbor, node, pathLen + 1);
            }
        }
    };

    // Try starting a path from every node
    for (int i = 0; i < n; i++)
    {
        dfs(i, -1, 1);
    }
    return maxLen;
}
