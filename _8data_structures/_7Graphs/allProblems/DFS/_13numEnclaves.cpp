
#include <bits/stdc++.h>
using namespace std;

// dfs
void dfs(vector<vector<int>> &grid, int r, int c, int m, int n)
{
    if (r < 0 || r >= m || c < 0 || c >= n || grid[r][c] == 0)
        return;

    grid[r][c] = 0; // Mark as visited by sinking the land

    dfs(grid, r + 1, c, m, n);
    dfs(grid, r - 1, c, m, n);
    dfs(grid, r, c + 1, m, n);
    dfs(grid, r, c - 1, m, n);
}

int numEnclaves(vector<vector<int>> &grid)
{
    int m = grid.size(), n = grid[0].size();

    // Flood fill from all boundary land cells
    // 1st col and last col
    for (int i = 0; i < m; i++)
    {
        if (grid[i][0] == 1)
            dfs(grid, i, 0, m, n);
        if (grid[i][n - 1] == 1)
            dfs(grid, i, n - 1, m, n);
    }
    // 1st row and last row
    for (int j = 0; j < n; j++)
    {
        if (grid[0][j] == 1)
            dfs(grid, 0, j, m, n);
        if (grid[m - 1][j] == 1)
            dfs(grid, m - 1, j, m, n);
    }

    // Count remaining land cells (enclaves)
    int count = 0;
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (grid[i][j] == 1)
                count++;
        }
    }
    return count;
}

// bfs
int numEnclaves(vector<vector<int>> &grid)
{
    int m = grid.size(), n = grid[0].size();

    queue<pair<int, int>> q;

    int row[4] = {-1, 1, 0, 0};
    int col[4] = {0, 0, -1, 1};

    // Push all boundary land cells
    for (int i = 0; i < m; i++)
    {
        if (grid[i][0] == 1)
        {
            q.push({i, 0});
            grid[i][0] = 0;
        }

        if (grid[i][n - 1] == 1)
        {
            q.push({i, n - 1});
            grid[i][n - 1] = 0;
        }
    }

    for (int j = 0; j < n; j++)
    {
        if (grid[0][j] == 1)
        {
            q.push({0, j});
            grid[0][j] = 0;
        }

        if (grid[m - 1][j] == 1)
        {
            q.push({m - 1, j});
            grid[m - 1][j] = 0;
        }
    }

    // BFS traversal
    while (!q.empty())
    {
        auto [r, c] = q.front();
        q.pop();

        for (int k = 0; k < 4; k++)
        {
            int nr = r + row[k];
            int nc = c + col[k];

            if (nr >= 0 && nr < m && nc >= 0 && nc < n &&
                grid[nr][nc] == 1)
            {
                grid[nr][nc] = 0;
                q.push({nr, nc});
            }
        }
    }

    // Count remaining land cells
    int count = 0;

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (grid[i][j] == 1)
                count++;
        }
    }

    return count;
}