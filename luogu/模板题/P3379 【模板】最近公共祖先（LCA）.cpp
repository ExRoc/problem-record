#include <bits/stdc++.h>
using namespace std;

class LCA {
   public:
    explicit LCA(int n) : node_count_(n) {
        graph_.assign(n, {});
        max_log_ = 1;
        while ((1LL << max_log_) <= node_count_) {
            ++max_log_;
        }
    }

    void AddEdge(int u, int v) {
        graph_[u].push_back(v);
        graph_[v].push_back(u);
    }

    void Build(int root) {
        depth_.assign(node_count_, 0);
        ancestors_.assign(node_count_ * max_log_, 0);
        DFS(root, root);
        built_ = true;
    }

    int Query(int u, int v) const {
        assert(built_);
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
            return u;
        }
        for (int k = max_log_ - 1; k >= 0; --k) {
            int au = ancestors_[u * max_log_ + k];
            int av = ancestors_[v * max_log_ + k];
            if (au != av) {
                u = au;
                v = av;
            }
        }
        return ancestors_[u * max_log_ + 0];
    }

    int Distance(int u, int v) const {
        int lca = Query(u, v);
        return depth_[u] + depth_[v] - 2 * depth_[lca];
    }

   private:
    void DFS(int u, int parent_u) {
        int base = u * max_log_;
        ancestors_[base + 0] = parent_u;
        for (int k = 1; k < max_log_; ++k) {
            int mid = ancestors_[base + (k - 1)];
            ancestors_[base + k] = ancestors_[mid * max_log_ + (k - 1)];
        }
        for (int v : graph_[u]) {
            if (v == parent_u) {
                continue;
            }
            depth_[v] = depth_[u] + 1;
            DFS(v, u);
        }
    }

    int node_count_;
    int max_log_;
    bool built_ = false;
    vector<int> ancestors_;
    vector<int> depth_;
    vector<vector<int>> graph_;
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M, S;
    cin >> N >> M >> S;
    LCA lca(N + 1);
    for (int i = 1; i < N; ++i) {
        int x, y;
        cin >> x >> y;
        lca.AddEdge(x, y);
    }
    lca.Build(S);
    while (M--) {
        int a, b;
        cin >> a >> b;
        cout << lca.Query(a, b) << '\n';
    }

    return 0;
}