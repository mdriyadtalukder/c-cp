#include <bits/stdc++.h>
using namespace std;
/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

// dfs
unordered_map<Node *, Node *> clones;

Node *cloneGraph(Node *node)
{
    if (!node)
        return nullptr;

    // If already cloned, return the clone (handles cycles)
    if (clones.count(node))
        return clones[node];

    // Create clone and add to map before recursing
    Node *clone = new Node(node->val);
    clones[node] = clone;

    // Recursively clone all neighbors
    for (Node *neighbor : node->neighbors)
    {
        clone->neighbors.push_back(cloneGraph(neighbor));
    }

    return clone;
}

// bfs
Node *cloneGraph(Node *node)
{
    if (!node)
        return nullptr;

    // Map from original node to its clone
    unordered_map<Node *, Node *> clones;
    clones[node] = new Node(node->val);

    queue<Node *> q;
    q.push(node);

    while (!q.empty())
    {
        Node *current = q.front();
        q.pop();
        for (Node *neighbor : current->neighbors)
        {
            // Clone neighbor if not already cloned
            if (clones.find(neighbor) == clones.end())
            {
                clones[neighbor] = new Node(neighbor->val);
                q.push(neighbor);
            }
            // Wire up the cloned neighbor
            clones[current]->neighbors.push_back(clones[neighbor]);
        }
    }

    return clones[node];
}