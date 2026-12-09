#include <bits/stdc++.h>
using namespace std;
// brute force

int orangesRotting(vector<vector<int>> &grid)
{
    int m = grid.size(), n = grid[0].size();
    int fresh = 0;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            if (grid[i][j] == 1)
                fresh++;

    int minutes = 0;
    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    while (fresh > 0)
    {
        vector<vector<bool>> toRot(m, vector<bool>(n, false));
        bool anyRotted = false;

        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (grid[i][j] == 2)
                {
                    for (auto &dir : directions)
                    {
                        int nr = i + dir[0], nc = j + dir[1];
                        if (nr >= 0 && nr < m && nc >= 0 && nc < n && grid[nr][nc] == 1)
                        {
                            toRot[nr][nc] = true;
                            anyRotted = true;
                        }
                    }
                }
            }
        }

        if (!anyRotted)
            return -1;

        for (int i = 0; i < m; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (toRot[i][j])
                {
                    grid[i][j] = 2;
                    fresh--;
                }
            }
        }
        minutes++;
    }

    return minutes;
}

// bfs(optimal)
int row[4] = {-1, 0, 1, 0}, col[4] = {0, 1, 0, -1};
int r, c;
bool valid(int i, int j)
{
    return i >= 0 && j >= 0 && i < r && j < c;
}
int orangesRotting(vector<vector<int>> &grid)
{
    r = grid.size();
    c = grid[0].size();
    queue<pair<int, int>> q;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (grid[i][j] == 2)
                q.push({i, j});
        }
    }
    int ct = 0;
    while (!q.empty())
    {
        int n = q.size();
        while (n--)
        {
            int i = q.front().first, j = q.front().second;
            q.pop();
            for (int k = 0; k < 4; k++)
            {
                int ni = i + row[k], nj = j + col[k];
                if (valid(ni, nj) && grid[ni][nj] == 1)
                {
                    grid[ni][nj] = 2;
                    q.push({ni, nj});
                }
            }
        }
        if (!q.empty())
            ct++;
    }

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (grid[i][j] == 1)
                return -1;
            ;
        }
    }
    return ct;
}