#include <bits/stdc++.h>
using namespace std;

class DSU {
   public:
    DSU() : n_(0) {}
    explicit DSU(int n) : n_(n), parent_or_size_(n, -1) {}

    int Merge(int a, int b) {
        assert(0 <= a && a < n_);
        assert(0 <= b && b < n_);
        int x = Leader(a);
        int y = Leader(b);
        if (x == y) {
            return x;
        }
        if (-parent_or_size_[x] < -parent_or_size_[y]) {
            swap(x, y);
        }
        parent_or_size_[x] += parent_or_size_[y];
        parent_or_size_[y] = x;
        return x;
    }

    bool Same(int a, int b) {
        assert(0 <= a && a < n_);
        assert(0 <= b && b < n_);
        return Leader(a) == Leader(b);
    }

    int Leader(int a) {
        assert(0 <= a && a < n_);
        return LeaderImpl(a);
    }

    int Size(int a) {
        assert(0 <= a && a < n_);
        return -parent_or_size_[Leader(a)];
    }

    vector<vector<int>> Groups() {
        vector<int> leader_buf(n_);
        vector<int> group_size(n_);
        for (int i = 0; i < n_; i++) {
            leader_buf[i] = Leader(i);
            group_size[leader_buf[i]]++;
        }
        vector<vector<int>> result(n_);
        for (int i = 0; i < n_; i++) {
            result[i].reserve(group_size[i]);
        }
        for (int i = 0; i < n_; i++) {
            result[leader_buf[i]].push_back(i);
        }
        result.erase(remove_if(result.begin(), result.end(),
                               [&](const vector<int>& v) { return v.empty(); }),
                     result.end());
        return result;
    }

   private:
    int n_;
    vector<int> parent_or_size_;

    int LeaderImpl(int a) {
        if (parent_or_size_[a] < 0) {
            return a;
        }
        return parent_or_size_[a] = LeaderImpl(parent_or_size_[a]);
    }
};

struct Edge {
    int u, v;

    Edge() {}

    Edge(int u, int v) : u(u), v(v) {}

    bool operator<(const Edge& other) const { return false; }
};

struct Node {
    int l, r;

    Node() {}

    Node(int l, int r) : l(l), r(r) {}

    void Merge(const Node& node, const Edge& edge) {
        if (edge.u == l) {
            if (edge.v == node.l) {
                l = node.r;
            } else if (edge.v == node.r) {
                l = node.l;
            }
        } else if (edge.u == r) {
            if (edge.v == node.l) {
                r = node.r;
            } else if (edge.v == node.r) {
                r = node.l;
            }
        } else if (edge.v == l) {
            if (edge.u == node.l) {
                l = node.r;
            } else if (edge.u == node.r) {
                l = node.l;
            }
        } else if (edge.v == r) {
            if (edge.u == node.l) {
                r = node.r;
            } else if (edge.u == node.r) {
                r = node.l;
            }
        }
    }

    bool operator<(const Node& other) const { return false; }
};

void dfs1(int root, int fa, const vector<vector<int>>& G,
          vector<vector<int>>& dp, vector<vector<vector<int>>>& choseIdxs) {
    int maxDIdx = -1;
    int maxDPos, maxD;
    int secDIdx = -1;
    int secDPos, secD;
    for (int i = 0; i < (int)G[root].size(); ++i) {
        int pos = G[root][i];
        if (pos == fa) {
            continue;
        }
        dfs1(pos, root, G, dp, choseIdxs);
        dp[root][0] += dp[pos][0];
        dp[root][1] += dp[pos][0];
        int d = 1 + dp[pos][1] - dp[pos][0];
        if (d <= 0) {
            continue;
        }
        if (maxDIdx == -1) {
            maxDIdx = i;
            maxDPos = pos;
            maxD = d;
            continue;
        }
        if (maxD < d) {
            secDIdx = maxDIdx;
            secDPos = maxDPos;
            secD = maxD;
            maxDIdx = i;
            maxDPos = pos;
            maxD = d;
            continue;
        }
        if (secDIdx == -1) {
            secDIdx = i;
            secDPos = pos;
            secD = d;
            continue;
        }
        if (secD < d) {
            secDIdx = i;
            secDPos = pos;
            secD = d;
        }
    }
    if (maxDIdx == -1) {
        return;
    }
    dp[root][1] += maxD;
    choseIdxs[root][1].push_back(maxDIdx);
    if (secDIdx == -1) {
        dp[root][0] += maxD;
        choseIdxs[root][0].push_back(maxDIdx);
    } else {
        dp[root][0] += maxD + secD;
        choseIdxs[root][0].push_back(maxDIdx);
        choseIdxs[root][0].push_back(secDIdx);
    }
}

void dfs2(int root, int fa, const vector<vector<int>>& G,
          vector<vector<vector<int>>>& choseIdxs, vector<Node>& nodes, DSU& dsu,
          int withFa, vector<Edge>& delEdges) {
    int leader = dsu.Leader(root);
    for (int idx : choseIdxs[root][withFa]) {
        nodes[leader].Merge(nodes[G[root][idx]], Edge(root, G[root][idx]));
        dsu.Merge(root, G[root][idx]);
    }
    for (int i = 0; i < (int)G[root].size(); ++i) {
        int pos = G[root][i];
        if (pos == fa) {
            continue;
        }
        int sonWithFa = 0;
        for (int idx : choseIdxs[root][withFa]) {
            if (idx == i) {
                sonWithFa = 1;
                break;
            }
        }
        if (sonWithFa == 0) {
            delEdges.push_back(Edge(root, pos));
        }
        dfs2(pos, root, G, choseIdxs, nodes, dsu, sonWithFa, delEdges);
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<vector<int>> G(n + 1);
        for (int i = 1; i < n; ++i) {
            int a, b;
            cin >> a >> b;
            G[a].push_back(b);
            G[b].push_back(a);
        }
        vector<vector<int>> dp(n + 1, vector<int>(2));
        vector<vector<vector<int>>> choseIdxs(n + 1, vector<vector<int>>(2));
        dfs1(1, 1, G, dp, choseIdxs);
        vector<Node> nodes(n + 1);
        for (int i = 1; i <= n; ++i) {
            nodes[i].l = nodes[i].r = i;
        }
        DSU dsu(n + 1);
        vector<Edge> delEdges;
        dfs2(1, 1, G, choseIdxs, nodes, dsu, 0, delEdges);
        int last = 0;
        vector<bool> vis(n + 1);
        vector<Edge> addEdges;
        for (int i = 1; i <= n; ++i) {
            int leader = dsu.Leader(i);
            if (vis[leader]) {
                continue;
            }
            vis[leader] = true;
            if (last == 0) {
                last = leader;
                continue;
            }
            addEdges.push_back(Edge(nodes[last].r, nodes[leader].l));
            last = leader;
        }
        cout << delEdges.size() << '\n';
        for (int i = 0; i < (int)delEdges.size(); ++i) {
            cout << delEdges[i].u << ' ' << delEdges[i].v << ' '
                 << addEdges[i].u << ' ' << addEdges[i].v << '\n';
        }
    }

    return 0;
}