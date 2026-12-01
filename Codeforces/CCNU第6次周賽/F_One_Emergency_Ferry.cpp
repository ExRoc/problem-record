#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int idx, u, v, type;

    Edge() {}

    Edge(int idx, int u, int v, int type) : idx(idx), u(u), v(v), type(type) {}

    bool operator<(const Edge& other) const { return false; }
};

int bfs(const vector<vector<Edge>>& G, int notUseEdgeIdx) {
    int n = G.size() - 1;
    const int INF = 0x3f3f3f3f;
    vector<vector<int>> dis(n + 1, vector<int>(2, INF));
    dis[1][0] = 0;
    queue<pair<int, int>> que;
    que.push(make_pair(1, 0));
    while (!que.empty()) {
        pair<int, int> tmp = que.front();
        que.pop();
        for (const Edge& edge : G[tmp.first]) {
            if (edge.type == 0 && edge.idx == notUseEdgeIdx) {
                continue;
            }
            if (tmp.second + edge.type <= 1 &&
                dis[edge.v][tmp.second + edge.type] == INF) {
                dis[edge.v][tmp.second + edge.type] =
                    dis[tmp.first][tmp.second] + 1;
                que.push(make_pair(edge.v, tmp.second + edge.type));
            }
        }
    }
    int ans = min(dis[n][0], dis[n][1]);
    return ans == INF ? -1 : ans;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, f;
    cin >> n >> m >> f;
    vector<vector<Edge>> G(n + 1);
    for (int i = 1; i <= m; ++i) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(Edge(i, u, v, 0));
    }
    for (int i = 1; i <= f; ++i) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(Edge(i, u, v, 1));
    }
    const int INF = 0x3f3f3f3f;
    vector<vector<int>> dis(n + 1, vector<int>(2, INF));
    vector<vector<Edge>> fromEdge(n + 1, vector<Edge>(2));
    queue<pair<int, int>> que;
    que.push(make_pair(1, 0));
    dis[1][0] = 0;
    while (!que.empty()) {
        pair<int, int> tmp = que.front();
        que.pop();
        for (const Edge& edge : G[tmp.first]) {
            if (tmp.second + edge.type <= 1 &&
                dis[edge.v][tmp.second + edge.type] == INF) {
                dis[edge.v][tmp.second + edge.type] =
                    dis[tmp.first][tmp.second] + 1;
                que.push(make_pair(edge.v, tmp.second + edge.type));
                fromEdge[edge.v][tmp.second + edge.type] = edge;
            }
        }
    }
    pair<int, int> ed, edTmp;
    if (dis[n][0] <= dis[n][1]) {
        ed = make_pair(n, 0);
    } else {
        ed = make_pair(n, 1);
    }
    edTmp = ed;
    pair<int, int> st = make_pair(1, 0);
    vector<bool> usedEdge(m + 1, false);
    if (dis[ed.first][ed.second] != INF) {
        while (ed != st) {
            Edge edge = fromEdge[ed.first][ed.second];
            usedEdge[edge.idx] = true;
            ed.first = edge.u;
            ed.second -= edge.type;
        }
    }
    ed = edTmp;
    for (int i = 1; i <= m; ++i) {
        if (!usedEdge[i]) {
            cout << (dis[ed.first][ed.second] == INF ? -1
                                                     : dis[ed.first][ed.second])
                 << '\n';
            continue;
        }
        cout << bfs(G, i) << '\n';
    }

    return 0;
}