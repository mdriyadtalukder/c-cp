
#include <bits/stdc++.h>
using namespace std;
//dfs(optimal)
vector<vector<int>> directions = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1}};

void DFS(vector<vector<int>> &heights, int i, int j,
         int prevCellVal, vector<vector<bool>> &visited)
{
    // Invalid cell
    if (i < 0 || i >= heights.size() ||
        j < 0 || j >= heights[0].size())
        return;

    if (heights[i][j] < prevCellVal || visited[i][j])
        return;

    visited[i][j] = true;

    for (auto &dir : directions)
    {
        int newI = i + dir[0];
        int newJ = j + dir[1];

        DFS(heights, newI, newJ, heights[i][j], visited);
    }
}

vector<vector<int>> pacificAtlantic(vector<vector<int>> &heights)
{
    int m = heights.size();    // rows
    int n = heights[0].size(); // cols

    vector<vector<int>> result;

    vector<vector<bool>> pacificVisited(m, vector<bool>(n, false));
    vector<vector<bool>> atlanticVisited(m, vector<bool>(n, false));

    // Top Row and Bottom Row
    for (int j = 0; j < n; j++)
    {
        DFS(heights, 0, j, INT_MIN, pacificVisited);      // top row
        DFS(heights, m - 1, j, INT_MIN, atlanticVisited); // last row
    }

    // First Column and Last Column
    for (int i = 0; i < m; i++)
    {
        DFS(heights, i, 0, INT_MIN, pacificVisited);      // top col
        DFS(heights, i, n - 1, INT_MIN, atlanticVisited); // last col
    }

    // Find common cells
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (pacificVisited[i][j] && atlanticVisited[i][j])
            {
                result.push_back({i, j});
            }
        }
    }

    return result;
}

// dfs(brute force)
vector<vector<int>> directions = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1}};

bool DFS(vector<vector<int>> &heights, int i, int j,
         int prevCellVal, vector<vector<bool>> &visited,
         bool isPacific)
{
    int m = heights.size();
    int n = heights[0].size();

    if (i < 0 || i >= m || j < 0 || j >= n)
        return false;

    if (heights[i][j] > prevCellVal || visited[i][j])
        return false;

    visited[i][j] = true;

    // Check whether we reached the required ocean
    if (isPacific && (i == 0 || j == 0))
        return true;

    if (!isPacific && (i == m - 1 || j == n - 1))
        return true;

    for (auto &dir : directions)
    {
        int newI = i + dir[0];
        int newJ = j + dir[1];

        if (DFS(heights, newI, newJ, heights[i][j],
                visited, isPacific))
            return true;
    }

    return false;
}

vector<vector<int>> pacificAtlantic(vector<vector<int>> &heights)
{
    int m = heights.size();
    int n = heights[0].size();

    vector<vector<int>> result;

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            vector<vector<bool>> pacificVisited(m, vector<bool>(n, false));
            vector<vector<bool>> atlanticVisited(m, vector<bool>(n, false));

            bool pacific = DFS(heights, i, j, INT_MAX,
                               pacificVisited, true);

            bool atlantic = DFS(heights, i, j, INT_MAX,
                                atlanticVisited, false);

            if (pacific && atlantic)
                result.push_back({i, j});
        }
    }

    return result;
}