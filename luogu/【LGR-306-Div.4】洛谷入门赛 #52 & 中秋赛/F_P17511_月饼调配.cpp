#include <bits/stdc++.h>
using namespace std;

struct Edge {
    int pos;
    long long c;

    Edge() {}

    Edge(int pos, long long c) : pos(pos), c(c) {}

    bool operator<(const Edge& other) const { return false; }
};

void dfs(int root, int fa, const vector<vector<Edge>>& G, vector<long long>& s,
         const vector<long long>& t, long long& ans) {
    for (const Edge& edge : G[root]) {
        if (edge.pos == fa) {
            continue;
        }
        dfs(edge.pos, root, G, s, t, ans);
        long long tmp = abs(s[edge.pos] - t[edge.pos]);
        ans += (tmp + edge.c - 1) / edge.c;
        s[root] -= t[edge.pos] - s[edge.pos];
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> s(N + 1), t(N + 1);
    for (int i = 1; i <= N; ++i) {
        cin >> s[i];
    }
    for (int i = 1; i <= N; ++i) {
        cin >> t[i];
    }
    vector<vector<Edge>> G(N + 1);
    for (int i = 1; i < N; ++i) {
        int u, v;
        long long c;
        cin >> u >> v >> c;
        G[u].push_back(Edge(v, c));
        G[v].push_back(Edge(u, c));
    }
    long long ans = 0;
    dfs(1, 1, G, s, t, ans);
    cout << ans << '\n';

    return 0;
}