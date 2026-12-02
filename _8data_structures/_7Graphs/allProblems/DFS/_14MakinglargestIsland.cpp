
#include <bits/stdc++.h>
using namespace std;

// dfs(brute force)
vector<vector<int>> directions = {
    {-1, 0}, {1, 0}, {0, -1}, {0, 1}};

int n;

int DFS(vector<vector<int>> &grid, int i, int j,
        vector<vector<bool>> &visited)
{

    if (i < 0 || i >= n || j < 0 || j >= n ||
        grid[i][j] == 0 || visited[i][j])
    {
        return 0;
    }

    visited[i][j] = true;

    int size = 1;

    for (vector<int> &dir : directions)
    {
        int x = i + dir[0];
        int y = j + dir[1];

        size += DFS(grid, x, y, visited);
    }

    return size;
}

int largestIsland(vector<vector<int>> &grid)
{

    n = grid.size();

    int maxArea = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {

            if (grid[i][j] == 0)
            {

                // Convert 0 into 1
                grid[i][j] = 1;

                int largestIslandSize = 0;

                vector<vector<bool>> visited(
                    n, vector<bool>(n, false));

                for (int x = 0; x < n; x++)
                {
                    for (int y = 0; y < n; y++)
                    {

                        if (grid[x][y] == 1 && !visited[x][y])
                        {

                            largestIslandSize = max(
                                largestIslandSize,
                                DFS(grid, x, y, visited));
                        }
                    }
                }

                maxArea = max(maxArea, largestIslandSize);

                // Undo: Convert 1 back into 0
                grid[i][j] = 0;
            }
        }
    }

    // Handle the case where all cells are already 1
    if (maxArea == 0)
        return n * n;

    return maxArea;
}

// dfs(optimal)

vector<vector<int>> directions = {
    {-1, 0}, {1, 0}, {0, -1}, {0, 1}};

int n;

int DFS(vector<vector<int>> &grid, int i, int j,
        int id, vector<vector<bool>> &visited)
{

    if (i < 0 || i >= n || j < 0 || j >= n ||
        grid[i][j] == 0 || visited[i][j])
    {
        return 0;
    }

    grid[i][j] = id;
    visited[i][j] = true;

    int size = 1;

    for (vector<int> &dir : directions)
    {
        int x = i + dir[0];
        int y = j + dir[1];

        size += DFS(grid, x, y, id, visited);
    }

    return size;
}

int largestIsland(vector<vector<int>> &grid)
{

    n = grid.size();

    int maxArea = 0;
    int id = 2;

    unordered_map<int, int> mp;

    vector<vector<bool>> visited(
        n, vector<bool>(n, false));

    // Step 1: Identify each island and calculate its area
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {

            if (grid[i][j] == 1 && !visited[i][j])
            {

                int size = DFS(grid, i, j, id, visited);

                maxArea = max(maxArea, size);

                mp[id] = size;

                id++;
            }
        }
    }

    // Step 2: Try converting every 0 into 1
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {

            if (grid[i][j] == 0)
            {

                unordered_set<int> uniqueIds;

                // Step 3: Find unique neighboring islands
                for (vector<int> &dir : directions)
                {

                    int x = i + dir[0];
                    int y = j + dir[1];

                    if (x >= 0 && x < n &&
                        y >= 0 && y < n &&
                        grid[x][y] != 0)
                    {

                        uniqueIds.insert(grid[x][y]);
                    }
                }

                // Step 4: Calculate combined island size
                int overallSize = 1;

                for (auto &islandId : uniqueIds)
                {
                    overallSize += mp[islandId];
                }

                maxArea = max(maxArea, overallSize);
            }
        }
    }

    return maxArea;
}
