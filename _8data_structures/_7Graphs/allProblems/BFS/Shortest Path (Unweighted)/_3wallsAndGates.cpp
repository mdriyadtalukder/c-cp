#include <bits/stdc++.h>
using namespace std;

// bfs (brute force)

void wallsAndGates(vector<vector<int>> &rooms)
{
    int m = rooms.size(), n = rooms[0].size();
    int INF = INT_MAX;
    int dirs[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (rooms[i][j] != INF)
                continue;

            // BFS from this empty room to find nearest gate
            queue<pair<int, int>> q;
            vector<vector<bool>> visited(m, vector<bool>(n, false));
            q.push({i, j});
            visited[i][j] = true;
            int dist = 0;
            bool found = false;

            while (!q.empty() && !found)
            {
                int sz = q.size();
                dist++;
                for (int k = 0; k < sz && !found; k++)
                {
                    auto [r0, c0] = q.front();
                    q.pop();
                    for (auto &d : dirs)
                    {
                        int r = r0 + d[0], c = c0 + d[1];
                        if (r < 0 || r >= m || c < 0 || c >= n)
                            continue;
                        if (visited[r][c] || rooms[r][c] == -1)
                            continue;
                        if (rooms[r][c] == 0)
                        {
                            rooms[i][j] = dist;
                            found = true;
                            break;
                        }
                        visited[r][c] = true;
                        q.push({r, c});
                    }
                }
            }
        }
    }
}

// bfs(optimal)
void wallsAndGates(vector<vector<int>> &rooms)
{
    int m = rooms.size(), n = rooms[0].size();
    int INF = INT_MAX;
    int dirs[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    queue<pair<int, int>> q;

    // Add all gates to the queue as starting points
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (rooms[i][j] == 0)
            {
                q.push({i, j});
            }
        }
    }

    // BFS from all gates simultaneously
    while (!q.empty())
    {
        auto [row, col] = q.front();
        q.pop();
        for (auto &d : dirs)
        {
            int r = row + d[0], c = col + d[1];
            // Only process unvisited empty rooms (still INF)
            if (r < 0 || r >= m || c < 0 || c >= n)
                continue;
            if (rooms[r][c] != INF)
                continue;
            rooms[r][c] = rooms[row][col] + 1;
            q.push({r, c});
        }
    }
}