#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

const int N = 5;
vector<pair<int, int>> g[N];

// Add road
void addEdge(int u, int v, int w) {
    g[u].push_back({v, w});
    g[v].push_back({u, w});
}

// DFS traversal
void DFS(int u, bool vis[]) {
    vis[u] = true;
    cout << u << " ";

    for (auto x : g[u])
        if (!vis[x.first])
            DFS(x.first, vis);
}

// BFS traversal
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

// Dijkstra shortest path
void dijkstra(int s) {
    int d[N];
    fill(d, d + N, 9999);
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

    cout << "\nShortest distances: ";
    for (int i = 0; i < N; i++)
        cout << d[i] << " ";
}

// Kruskal MST
void kruskal() {
    vector<tuple<int, int, int>> e;
    for (int u = 0; u < N; u++)
        for (auto x : g[u])
            if (u < x.first)
                e.push_back({x.second, u, x.first});

    sort(e.begin(), e.end());

    int p[N];
    for (int i = 0; i < N; i++) p[i] = i;

    int cost = 0;
    cout << "\nMST edges: ";

    for (auto x : e) {
        int w, u, v;
        tie(w, u, v) = x;

        int a = u, b = v;
        while (p[a] != a) a = p[a];
        while (p[b] != b) b = p[b];

        if (a != b) {
            p[a] = b;
            cost += w;
            cout << u << "-" << v << " ";
        }
    }

    cout << "\nMST Cost: " << cost;
}

int main() {
    addEdge(0, 1, 4);
    addEdge(0, 2, 2);
    addEdge(1, 2, 1);
    addEdge(1, 3, 5);
    addEdge(2, 4, 3);
    addEdge(3, 4, 2);

    bool vis[N] = {};

    cout << "DFS: ";
    DFS(0, vis);

    cout << "\nBFS: ";
    BFS(0);

    dijkstra(0);
    kruskal();

    return 0;
}
