#include<iostream>
#include<vector>
#include<omp.h>

using namespace std;

const int MAXN = 100005;

vector<int> adj[MAXN];
bool visited[MAXN];

void dfs(int node)
{
    visited[node] = true;

    #pragma omp critical
    {
        cout << node << " ";
    }

    #pragma omp parallel for
    for(int i = 0; i < adj[node].size(); i++)
    {
        int next = adj[node][i];
            if(!visited[next])
            {
            dfs(next);
            }
    }
}

int main()
{
    int n, m;

    cout << "Enter number of nodes and edges: ";
    cin >> n >> m;

    cout << "Enter edges:\n";

    for(int i = 0; i < m; i++)
    {
        int u, v;

        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    int root;

    cout << "Enter start node: ";
    cin >> root;

    double start = omp_get_wtime();

    dfs(root);

    double end = omp_get_wtime();

    cout << "\nExecution Time: " << (end - start) << " seconds\n";

    return 0;
}