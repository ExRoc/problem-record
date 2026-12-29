#include <bits/stdc++.h>
using namespace std;

class EccGraph {
   public:
    EccGraph() : n_(0) {}
    explicit EccGraph(int n) : n_(n), g_(n) {}

    int NumVertices() const { return n_; }

    void AddEdge(int from, int to) {
        assert(0 <= from && from < n_);
        assert(0 <= to && to < n_);
        int id = (int)edges_.size();
        edges_.push_back(id);
        g_[from].push_back({to, id});
        g_[to].push_back({from, id});
    }

    pair<int, vector<int>> EccIds() {
        int now_ord = 0;
        int group_num = 0;
        vector<int> visited;
        vector<int> low(n_);
        vector<int> ord(n_, -1);
        vector<int> ids(n_);
        visited.reserve(n_);
        for (int i = 0; i < n_; ++i) {
            if (ord[i] == -1) {
                DFS(i, -1, now_ord, group_num, ord, low, ids, visited);
                while (!visited.empty()) {
                    int u = visited.back();
                    visited.pop_back();
                    ids[u] = group_num;
                }
                ++group_num;
            }
        }
        return {group_num, ids};
    }

    vector<vector<int>> Ecc() {
        auto ids = EccIds();
        int group_num = ids.first;
        vector<int> counts(group_num);
        for (int x : ids.second) {
            ++counts[x];
        }
        vector<vector<int>> groups(group_num);
        for (int i = 0; i < group_num; ++i) {
            groups[i].reserve(counts[i]);
        }
        for (int i = 0; i < n_; ++i) {
            groups[ids.second[i]].push_back(i);
        }
        return groups;
    }

   private:
    int n_;
    vector<int> edges_;
    vector<vector<pair<int, int>>> g_;

    void DFS(int v, int parent_edge_id, int& now_ord, int& group_num,
             vector<int>& ord, vector<int>& low, vector<int>& ids,
             vector<int>& visited) {
        low[v] = ord[v] = now_ord++;
        visited.push_back(v);
        for (auto [to, edge_id] : g_[v]) {
            if (edge_id == parent_edge_id) {
                continue;
            }
            if (ord[to] == -1) {
                DFS(to, edge_id, now_ord, group_num, ord, low, ids, visited);
                low[v] = min(low[v], low[to]);
                if (low[to] > ord[v]) {
                    while (true) {
                        int u = visited.back();
                        visited.pop_back();
                        ids[u] = group_num;
                        if (u == to) {
                            break;
                        }
                    }
                    ++group_num;
                }
            } else {
                low[v] = min(low[v], ord[to]);
            }
        }
    }
};

class LCA {
   public:
    explicit LCA(int n) : node_count_(n) {
        graph_.assign(n, {});
        max_log_ = 1;
        while ((1LL << max_log_) <= node_count_) {
            ++max_log_;
        }
        depth_.assign(n, 0);
        ancestors_.assign(n * max_log_, 0);
    }

    void AddEdge(int u, int v) {
        graph_[u].push_back(v);
        graph_[v].push_back(u);
    }

    void Build(int root) {
        depth_.assign(node_count_, 0);
        ancestors_.assign(node_count_ * max_log_, 0);
        DFS(root, root);
    }

    int Query(int u, int v) const {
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
            if (ancestors_[u * max_log_ + k] != ancestors_[v * max_log_ + k]) {
                u = ancestors_[u * max_log_ + k];
                v = ancestors_[v * max_log_ + k];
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
        ancestors_[u * max_log_ + 0] = parent_u;
        for (int k = 1; k < max_log_; ++k) {
            int mid = ancestors_[u * max_log_ + (k - 1)];
            ancestors_[u * max_log_ + k] = ancestors_[mid * max_log_ + (k - 1)];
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
    vector<int> ancestors_;
    vector<int> depth_;
    vector<vector<int>> graph_;
};

struct Edge {
    int u, v;
    long long w;

    Edge() {}

    Edge(int u, int v, long long w) : u(u), v(v), w(w) {}

    bool operator<(const Edge& other) const { return false; }
};

void dfs1(int root, int fa, const vector<vector<Edge>>& tree,
          const vector<int>& cnt, vector<bool>& flag, long long& A) {
    flag[root] = (cnt[root] > 1);
    for (const Edge& edge : tree[root]) {
        int pos = edge.v;
        if (pos == fa) {
            continue;
        }
        dfs1(pos, root, tree, cnt, flag, A);
        if (flag[pos]) {
            flag[root] = true;
            A += edge.w;
        }
    }
}

void dfs2(int root, int fa, const vector<vector<Edge>>& tree,
          const vector<bool> flag, vector<long long>& h) {
    for (const Edge edge : tree[root]) {
        int pos = edge.v;
        if (pos == fa) {
            continue;
        }
        h[pos] = h[root];
        if (!flag[pos]) {
            h[pos] += edge.w;
        }
        dfs2(pos, root, tree, flag, h);
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    EccGraph G(n + 1);
    vector<Edge> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].u >> edges[i].v >> edges[i].w;
        G.AddEdge(edges[i].u, edges[i].v);
    }

    auto [groupNum, ids] = G.EccIds();
    long long W = 0;
    vector<vector<Edge>> tree(groupNum);
    int root = 1;
    bool hasLoop = false;
    LCA lca(groupNum);
    for (int i = 0; i < m; ++i) {
        int uid = ids[edges[i].u];
        int vid = ids[edges[i].v];
        long long w = edges[i].w;
        if (uid == vid) {
            W += edges[i].w;
            root = uid;
            hasLoop = true;
        } else {
            tree[uid].push_back(Edge(uid, vid, w));
            tree[vid].push_back(Edge(vid, uid, w));
            lca.AddEdge(uid, vid);
        }
    }
    lca.Build(root);

    vector<int> cnt(n + 1);
    for (int id : ids) {
        ++cnt[id];
    }
    long long A = 0;
    vector<bool> flag(n + 1);
    dfs1(root, root, tree, cnt, flag, A);
    vector<long long> h(n + 1);
    dfs2(root, root, tree, flag, h);

    int q;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        int lcaPos = lca.Query(ids[a], ids[b]);
        long long ans = W + A + h[ids[a]] + h[ids[b]] - h[lcaPos];
        if (!hasLoop) {
            ans -= h[lcaPos];
        }
        cout << ans << '\n';
    }

    return 0;
}