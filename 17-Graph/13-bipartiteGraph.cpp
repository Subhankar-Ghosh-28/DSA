// color with only 2, no adjacet nodes are same color if it is then it is not a biparttite graph

#include <bits/stdc++.h>
using namespace std;

class BFS
{
private:
    bool check(int start, int v, vector<int> adj[], int color[])
    {
        queue<int> q;
        q.push(start);
        color[start] = 0;

        while (!q.empty())
        {
            int node = q.front();
            q.pop();

            for (auto it : adj[node])
            {

                // if the adjacent node is not yet colored
                // give the opposite color of the node
                if (color[it] == -1)
                {
                    color[it] = !color[node];
                    q.push(it);
                }
                else if (color[it] == color[node])
                {
                    return false;
                }
            }
        }
        return true;
    }

public:
    bool isBipartite(int v, vector<int> adj[])
    {
        int color[v];
        fill(color, color + v, -1);

        // when the graph have component
        for (int i = 0; i < v; i++)
        {
            if (color[i] == -1)
            {
                if (check(i, v, adj, color) == false)
                {
                    return false;
                }
            }
        }
        return true;

        // TC->O(N) + O(2E);
        // SC->O(3N);
    }
};

class DFS
{
public:
    bool dfs(int node, int col, vector<int> adj[], int color[])
    {
        color[node] = col;

        for (auto it : adj[node])
        {
            if (color[it] == -1)
            {
                dfs(it, !col, adj, color);
            }
            else if (color[it] == col)
            {
                return false;
            }
        }
        return true;
    }
    bool isBipartite(int v, vector<int> adj[])
    {
        int color[v];

        for (int i = 0; i < v; i++)
        {
            color[i] = -1;
        }

        for (int i = 0; i < v; i++)
        {
            if (color[i] == -1)
            {
                if (dfs(i, 0, adj, color) == false)
                {
                    return false;
                }
            }
        }
        return true;
        // TC->O(N) + O(2E);
        // SC->O(N);
    }
};

int main()
{
    int v = 6;
    vector<int> adj[v];

    auto addEdge = [&](int u, int w)
    {
        adj[u].push_back(w);
        adj[w].push_back(u);
    };

    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(1, 4);
    addEdge(2, 3);
    addEdge(3, 5);

    DFS solution;
    cout << (solution.isBipartite(v, adj) ? "Bipartite graph" : "Not a bipartite graph") << '\n';

    return 0;
}