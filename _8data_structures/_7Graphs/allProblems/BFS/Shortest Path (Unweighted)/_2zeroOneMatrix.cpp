#include <bits/stdc++.h>
using namespace std;

// bfs(brute force)
vector<vector<int>> directions{{0, 1}, {0, -1}, {-1, 0}, {1, 0}};

int m, n;

vector<vector<int>> updateMatrix(vector<vector<int>> &mat)
{
    m = mat.size();
    n = mat[0].size();

    vector<vector<int>> ans(m, vector<int>(n, 0));

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {

            if (mat[i][j] == 0)
            {
                ans[i][j] = 0;
                continue;
            }

            queue<pair<int, int>> que;
            vector<vector<int>> visited(m, vector<int>(n, 0));

            que.push({i, j});
            visited[i][j] = 1;

            int steps = 0;
            bool found = false;

            while (!que.empty() && !found)
            {
                int sz = que.size();

                while (sz--)
                {
                    int x = que.front().first;
                    int y = que.front().second;
                    que.pop();

                    if (mat[x][y] == 0)
                    {
                        ans[i][j] = steps;
                        found = true;
                        break;
                    }

                    for (auto &dir : directions)
                    {
                        int ni = x + dir[0];
                        int nj = y + dir[1];

                        if (ni >= 0 && ni < m && nj >= 0 && nj < n &&
                            !visited[ni][nj])
                        {

                            visited[ni][nj] = 1;
                            que.push({ni, nj});
                        }
                    }
                }

                steps++;
            }
        }
    }

    return ans;
}

// bfs(optimal)
vector<vector<int>> directions{{0, 1}, {0, -1}, {-1, 0}, {1, 0}};

int m, n;

vector<vector<int>> updateMatrix(vector<vector<int>> &mat)
{
    m = mat.size();
    n = mat[0].size();

    queue<pair<int, int>> que;
    vector<vector<int>> dist(m, vector<int>(n, -1));

    // Push all 0 cells into the queue
    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (mat[i][j] == 0)
            {
                dist[i][j] = 0;
                que.push({i, j});
            }
        }
    }

    // Multi-source BFS
    while (!que.empty())
    {
        int i = que.front().first;
        int j = que.front().second;
        que.pop();

        for (auto &dir : directions)
        {
            int ni = i + dir[0];
            int nj = j + dir[1];

            // Check boundaries and visited cells
            if (ni >= 0 && ni < m && nj >= 0 && nj < n &&
                dist[ni][nj] == -1)
            {

                dist[ni][nj] = 1 + dist[i][j];
                que.push({ni, nj});
            }
        }
    }

    return dist;
}