#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int N = 5;
vector<pair<int, int>> g[N];

// Add delivery route
void addEdge(int u, int v, int w) {
    g[u].push_back({v, w});
    g[v].push_back({u, w});
}

// BFS
void BFS(int s) {
    bool vis[N] = {};
    queue<int> q;
    q.push(s);
    vis[s] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << u << " ";

        for (auto x : g[u])
            if (!vis[x.first]) {
                vis[x.first] = true;
                q.push(x.first);
            }
    }
}

// DFS
void DFS(int u, bool vis[]) {
    vis[u] = true;
    cout << u << " ";

    for (auto x : g[u])
        if (!vis[x.first])
            DFS(x.first, vis);
}

// Shortest delivery route
void dijkstra(int s) {
    int d[N];
    for (int i = 0; i < N; i++) d[i] = 9999;
    d[s] = 0;

    priority_queue<pair<int, int>,
    vector<pair<int, int>>, greater<pair<int, int>>> q;
    q.push({0, s});

    while (!q.empty()) {
        int u = q.top().second;
        q.pop();

        for (auto x : g[u]) {
            int v = x.first, w = x.second;

            if (d[u] + w < d[v]) {
                d[v] = d[u] + w;
                q.push({d[v], v});
            }
        }
    }

    cout << "\nShortest routes: ";
    for (int i = 0; i < N; i++)
        cout << d[i] << " ";
}

// Minimum cost delivery network
void prim() {
    bool vis[N] = {};
    int cost = 0;

    priority_queue<pair<int, int>,
    vector<pair<int, int>>, greater<pair<int, int>>> q;

    q.push({0, 0});

    cout << "\nMST nodes: ";

    while (!q.empty()) {
        int w = q.top().first;
        int u = q.top().second;
        q.pop();

        if (vis[u]) continue;

        vis[u] = true;
        cost += w;

        if (w != 0) cout << u << " ";

        for (auto x : g[u])
            if (!vis[x.first])
                q.push({x.second, x.first});
    }

    cout << "\nMinimum Cost: " << cost;
}

int main() {
    addEdge(0, 1, 4);
    addEdge(0, 2, 8);
    addEdge(1, 2, 2);
    addEdge(1, 3, 6);
    addEdge(2, 4, 3);
    addEdge(3, 4, 5);

    bool vis[N] = {};

    cout << "DFS: ";
    DFS(0, vis);

    cout << "\nBFS: ";
    BFS(0);

    dijkstra(0);
    prim();

    return 0;
}
