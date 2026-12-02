
#include <bits/stdc++.h>
using namespace std;

// bfs
int r;
int c;

// 4 directions (Up, Down, Left, Right)
int row[4] = {-1, 0, 1, 0}, col[4] = {0, 1, 0, -1};

bool valid(int i, int j)
{
    return i >= 0 && i < r && j >= 0 && j < c;
}

vector<vector<char>> fill(int n, int m, vector<vector<char>> mat)
{
    r = n;
    c = m;

    queue<pair<int, int>> q;

    //  First row
    for (int j = 0; j < c; j++)
    {
        if (mat[0][j] == 'O')
        {
            q.push({0, j});
            mat[0][j] = 'T';
        }
    }

    // Last row
    for (int j = 0; j < c; j++)
    {
        if (mat[r - 1][j] == 'O')
        {
            q.push({r - 1, j});
            mat[r - 1][j] = 'T';
        }
    }

    // First column
    for (int i = 1; i < r; i++)
    {
        if (mat[i][0] == 'O')
        {
            q.push({i, 0});
            mat[i][0] = 'T';
        }
    }

    // Last column
    for (int i = 1; i < r; i++)
    {
        if (mat[i][c - 1] == 'O')
        {
            q.push({i, c - 1});
            mat[i][c - 1] = 'T';
        }
    }

    while (!q.empty())
    {
        int i = q.front().first;
        int j = q.front().second;
        q.pop();

        // Visit all 4 neighbours
        for (int k = 0; k < 4; k++)
        {
            int ni = i + row[k];
            int nj = j + col[k];

            if (valid(ni, nj) && mat[ni][nj] == 'O')
            {
                mat[ni][nj] = 'T';
                q.push({ni, nj});
            }
        }
    }

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (mat[i][j] == 'O')
                mat[i][j] = 'X';
            else if (mat[i][j] == 'T')
                mat[i][j] = 'O';
        }
    }

    return mat;
}

// dfs
int r, c;
int row[4] = {-1, 0, 1, 0}, col[4] = {0, 1, 0, -1};

bool valid(int i, int j)
{
    return i >= 0 && j >= 0 && i < r && j < c;
}

void dfs(vector<vector<char>> &board, int i, int j)
{
    board[i][j] = 'T';

    for (int k = 0; k < 4; k++)
    {
        int ni = i + row[k], nj = j + col[k];

        if (valid(ni, nj) && board[ni][nj] == 'O')
        {
            dfs(board, ni, nj);
        }
    }
}

void solve(vector<vector<char>> &board)
{
    r = board.size();
    c = board[0].size();

    // 1st row
    for (int i = 0; i < c; i++)
    {
        if (board[0][i] == 'O')
        {
            dfs(board, 0, i);
        }
    }

    // last row
    for (int i = 0; i < c; i++)
    {
        if (board[r - 1][i] == 'O')
        {
            dfs(board, r - 1, i);
        }
    }
    // 1st col
    for (int i = 0; i < r; i++)
    {
        if (board[i][0] == 'O')
        {
            dfs(board, i, 0);
        }
    }

    // last col
    for (int i = 0; i < r; i++)
    {
        if (board[i][c - 1] == 'O')
        {
            dfs(board, i, c - 1);
        }
    }

    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (board[i][j] == 'O')
            {
                board[i][j] = 'X';
            }
            if (board[i][j] == 'T')
            {
                board[i][j] = 'O';
            }
        }
    }
}