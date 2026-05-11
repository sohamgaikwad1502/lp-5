#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>

using namespace std;

void parallel_bfs(vector<vector<int>>& adj, int start, int n) {
    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "\nBFS Traversal: ";

    while (!q.empty()) {

        int size = q.size();
        vector<int> level;

        // Store current level nodes
        for (int i = 0; i < size; i++) {
            level.push_back(q.front());
            q.pop();
        }

        // Parallel processing of current level
        #pragma omp parallel for
        for (int i = 0; i < level.size(); i++) {

            int node = level[i];

            // Print safely
            #pragma omp critical
            {
                cout << node << " ";
            }

            // Visit neighbors
            for (int nb : adj[node]) {

                #pragma omp critical
                {
                    if (!visited[nb]) {
                        visited[nb] = true;
                        q.push(nb);
                    }
                }
            }
        }
    }

    cout << endl;
}

int main() {

    int n, e, start;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    // 0-based indexing
    vector<vector<int>> adj(n);

    cout << "Enter edges (u v):\n";

    for (int i = 0; i < e; i++) {

        int u, v;
        cin >> u >> v;

        // Check valid node range
        if (u >= n || v >= n || u < 0 || v < 0) {
            cout << "Invalid node number!\n";
            return 0;
        }

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "Enter starting node: ";
    cin >> start;

    if (start >= n || start < 0) {
        cout << "Invalid starting node!\n";
        return 0;
    }

    parallel_bfs(adj, start, n);

    return 0;
}
