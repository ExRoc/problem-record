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

    int QueryV2(int u, int v) const {
        u -= base_index_;
        v -= base_index_;
        if (depth_[u] < depth_[v]) {
            swap(u, v);
        }
        for (int k = max_log_ - 1; k >= 0; --k) {
            if (depth_[ancestors_[u * max_log_ + k]] > depth_[v]) {
                u = ancestors_[u * max_log_ + k];
            }
        }
        return u + base_index_;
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

void dfs(int root, int fa, const vector<vector<int>>& G, vector<int>& ffa,
         vector<int>& son) {
    ffa[root] = fa;
    son[root] = 1;
    for (int pos : G[root]) {
        if (pos == fa) {
            continue;
        }
        dfs(pos, root, G, ffa, son);
        son[root] += son[pos];
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> G(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        G[u].push_back(v);
        G[v].push_back(u);
    }
    vector<int> fa(n + 1), son(n + 1);
    dfs(1, 1, G, fa, son);
    LCA lca(G, 1);
    int q;
    cin >> q;
    while (q--) {
        int u, v;
        cin >> u >> v;
        if (lca.Query(u, v) != u) {
            cout << n - son[u] << '\n';
            continue;
        }
        cout << son[lca.QueryV2(u, v)] << '\n';
    }

    return 0;
}