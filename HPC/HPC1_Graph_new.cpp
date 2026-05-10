#include <iostream>
#include <vector>
#include <queue>
#include <omp.h>
using namespace std;

class Graph {
    int v;
    vector<vector<int>> adj;

public:
    Graph(int n) {
        v = n;
        adj.resize(v);
    }

    void addEdge(int u, int w) {
        adj[u].push_back(w);
        adj[w].push_back(u); // undirected
    }

    // -------- Display Graph --------
    void display() {
        cout << "\nGraph (Adjacency List):\n";
        for (int i = 0; i < v; i++) {
            cout << i << " -> ";
            for (int j : adj[i])
                cout << j << " ";
            cout << endl;
        }
    }

    // -------- Parallel DFS --------
    void DFS(int start) {
        vector<bool> visited(v, false);

        #pragma omp parallel
        {
            #pragma omp single
            dfsUtil(start, visited);
        }
    }

    void dfsUtil(int node, vector<bool> &visited) {
    bool alreadyVisited = false;

    #pragma omp critical
    {
        if (visited[node])
            alreadyVisited = true;
        else {
            visited[node] = true;
            cout << node << " ";
        }
    }

    if (alreadyVisited) return;   // ✅ outside critical

    for (int next : adj[node]) {
        if (!visited[next]) {
            #pragma omp task
            dfsUtil(next, visited);
        }
    }
}

    // -------- Parallel BFS --------
    void BFS(int start) {
        vector<bool> visited(v, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        while (!q.empty()) {
            int node = q.front(); q.pop();
            cout << node << " ";

            #pragma omp parallel for
            for (int i = 0; i < adj[node].size(); i++) {
                int next = adj[node][i];

                if (!visited[next]) {
                    #pragma omp critical
                    {
                        if (!visited[next]) {
                            visited[next] = true;
                            q.push(next);
                        }
                    }
                }
            }
        }
    }
};

int main() {
    Graph g(5);

    // Undirected Graph (Tree-like)
    g.addEdge(0,1);
    g.addEdge(0,2);
    g.addEdge(1,3);
    g.addEdge(1,4);

    g.display();  // 👈 show graph

    cout << "\nDFS: ";
    double start = omp_get_wtime();
    g.DFS(0);
    double end = omp_get_wtime();
    cout << "\nTime: " << end - start;

    cout << "\n\nBFS: ";
    start = omp_get_wtime();
    g.BFS(0);
    end = omp_get_wtime();
    cout << "\nTime: " << end - start;

    return 0;
}