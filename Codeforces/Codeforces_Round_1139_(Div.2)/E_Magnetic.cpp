#include <bits/stdc++.h>
using namespace std;

class LCA {
   public:
    LCA(const vector<vector<int>>& graph, int base_index)
        : base_index_(base_index) {
        node_count_ = (int)graph.size() - base_index_;
        max_log_ = 1;
        while ((1LL << max_log_) <= node_count_) {
            ++max_log_;
        }
        depth_.assign(node_count_, 0);
        ancestors_.assign(node_count_ * max_log_, 0);
        Dfs(graph, 0, 0);
    }

    int Query(int u, int v) const {
        u -= base_index_;
        v -= base_index_;
        if (depth_[u] < depth_[v]) {
            swap(u, v);
        }
        int diff = depth_[u] - depth_[v];
        for (int k = 0; k < max_log_; ++k) {
            if (diff & (1 << k)) {
                u = ancestors_[u * max_log_ + k];
            }
        }
        if (u == v) {
            return u + base_index_;
        }
        for (int k = max_log_ - 1; k >= 0; --k) {
            if (ancestors_[u * max_log_ + k] != ancestors_[v * max_log_ + k]) {
                u = ancestors_[u * max_log_ + k];
                v = ancestors_[v * max_log_ + k];
            }
        }
        return ancestors_[u * max_log_ + 0] + base_index_;
    }

    int Distance(int u, int v) const {
        int lca = Query(u, v);
        return depth_[u - base_index_] + depth_[v - base_index_] -
               2 * depth_[lca - base_index_];
    }

   private:
    void Dfs(const vector<vector<int>>& graph, int u, int parent_u) {
        depth_[u] = depth_[parent_u] + 1;
        ancestors_[u * max_log_ + 0] = parent_u;
        for (int k = 1; k < max_log_; ++k) {
            int mid = ancestors_[u * max_log_ + (k - 1)];
            ancestors_[u * max_log_ + k] = ancestors_[mid * max_log_ + (k - 1)];
        }
        int real_u = u + base_index_;
        for (int real_v : graph[real_u]) {
            int v = real_v - base_index_;
            if (v == parent_u) {
                continue;
            }
            Dfs(graph, v, u);
        }
    }

    int node_count_;
    int max_log_;
    int base_index_;
    vector<int> ancestors_;
    vector<int> depth_;
};

void dfs1(int root, int fa, const vector<vector<int>>& G, vector<int>& dp) {
    if ((int)G[root].size() == 1) {
        dp[root] = 0;
    }
    dp[root] = min(dp[root], dp[fa] + 1);
    for (int pos : G[root]) {
        if (pos == fa) {
            continue;
        }
        dfs1(pos, root, G, dp);
        dp[root] = min(dp[root], dp[pos] + 1);
    }
}

void dfs2(int root, int fa, const vector<vector<int>>& G, vector<int>& dis,
          int depth, const vector<int>& dp) {
    dis[root] = min(dis[fa] + 1, depth + 2 * dp[root]);
    for (int pos : G[root]) {
        if (pos == fa) {
            continue;
        }
        dfs2(pos, root, G, dis, depth + 1, dp);
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int INF = 0x3f3f3f3f;
    int t;
    cin >> t;
    while (t--) {
        int n, a, b;
        cin >> n >> a >> b;
        vector<vector<int>> G(n + 1);
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            G[u].push_back(v);
            G[v].push_back(u);
        }
        LCA lca(G, 1);
        int ans = INT_MAX;
        for (int i = 1; i <= n; ++i) {
            if ((int)G[i].size() == 1) {
                ans = min(ans, max(lca.Distance(a, i), lca.Distance(b, i)));
            }
        }
        int disAB = lca.Distance(a, b);
        if (disAB % 2 == 0) {
            for (int i = 1; i <= n; ++i) {
                if ((int)G[i].size() >= 3) {
                    ans = min(ans, max(lca.Distance(a, i), lca.Distance(b, i)));
                }
            }
            cout << ans << '\n';
            continue;
        }
        vector<int> dp(n + 1, INF);
        if ((int)G[1].size() == 1) {
            dp[1] = 0;
        }
        dfs1(1, 1, G, dp);
        dfs1(1, 1, G, dp);
        vector<int> disA(n + 1, INF);
        dfs2(a, a, G, disA, 0, dp);
        vector<int> disB(n + 1, INF);
        dfs2(b, b, G, disB, 0, dp);
        for (int i = 1; i <= n; ++i) {
            if ((int)G[i].size() >= 3) {
                ans = min({ans, max(disA[i] + 1, lca.Distance(b, i)),
                           max(disB[i] + 1, lca.Distance(a, i))});
            }
        }
        cout << ans << '\n';
    }

    return 0;
}