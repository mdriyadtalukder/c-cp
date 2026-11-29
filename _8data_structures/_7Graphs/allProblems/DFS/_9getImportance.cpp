#include <bits/stdc++.h>
using namespace std;
// dfs
int dfs(unordered_map<int, Employee *> &empMap, int id)
{
    Employee *emp = empMap[id];
    int total = emp->importance;
    // Recursively add importance of every subordinate
    for (int subId : emp->subordinates)
    {
        total += dfs(empMap, subId);
    }
    return total;
}
int getImportance(vector<Employee *> employees, int id)
{
    // Build a map from employee ID to employee pointer for O(1) lookup
    unordered_map<int, Employee *> empMap;
    for (Employee *emp : employees)
    {
        empMap[emp->id] = emp;
    }
    return dfs(empMap, id);
}

// bfs

int getImportance(vector<Employee *> employees, int id)
{
    // Build a map from employee ID to employee pointer for O(1) lookup
    unordered_map<int, Employee *> empMap;
    for (Employee *emp : employees)
    {
        empMap[emp->id] = emp;
    }

    int total = 0;
    queue<int> q;
    q.push(id);

    while (!q.empty())
    {
        int currId = q.front();
        q.pop();
        Employee *emp = empMap[currId];
        total += emp->importance;
        // Enqueue all subordinate IDs for processing
        for (int subId : emp->subordinates)
        {
            q.push(subId);
        }
    }

    return total;
}
