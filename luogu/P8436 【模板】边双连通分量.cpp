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
        int id = (int)edges_.size();  // 修复：每条边唯一 id
        edges_.push_back(id);
        g_[from].push_back({to, id});
        g_[to].push_back({from, id});
    }

    pair<int, vector<int>> EccIds() {
        int now_ord = 0, group_num = 0;
        vector<int> visited, low(n_), ord(n_, -1), ids(n_);
        visited.reserve(n_);
        for (int i = 0; i < n_; i++) {
            if (ord[i] == -1) {
                Dfs(i, -1, now_ord, group_num, ord, low, ids, visited);
                while (!visited.empty()) {
                    int u = visited.back();
                    visited.pop_back();
                    ids[u] = group_num;
                }
                group_num++;
            }
        }
        return {group_num, ids};
    }

    vector<vector<int>> Ecc() {
        auto ids = EccIds();
        int group_num = ids.first;
        vector<int> counts(group_num);
        for (auto x : ids.second) {
            counts[x]++;
        }
        vector<vector<int>> groups(group_num);
        for (int i = 0; i < group_num; i++) {
            groups[i].reserve(counts[i]);
        }
        for (int i = 0; i < n_; i++) {
            groups[ids.second[i]].push_back(i);
        }
        return groups;
    }

   private:
    int n_;
    vector<int> edges_;
    vector<vector<pair<int, int>>> g_;

    void Dfs(int v, int parent_edge_id, int& now_ord, int& group_num,
             vector<int>& ord, vector<int>& low, vector<int>& ids,
             vector<int>& visited) {
        low[v] = ord[v] = now_ord++;
        visited.push_back(v);
        for (auto [to, edge_id] : g_[v]) {
            if (edge_id == parent_edge_id) {
                continue;
            }
            if (ord[to] == -1) {
                Dfs(to, edge_id, now_ord, group_num, ord, low, ids, visited);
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
                    group_num++;
                }
            } else {
                low[v] = min(low[v], ord[to]);
            }
        }
    }
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    EccGraph G(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        G.AddEdge(u, v);
    }
    vector<vector<int>> eccs = G.Ecc();
    cout << eccs.size() - 1 << '\n';
    for (int i = 1; i < (int)eccs.size(); ++i) {
        cout << eccs[i].size() << ' ';
        for (int j = 0; j < (int)eccs[i].size(); ++j) {
            cout << eccs[i][j] << ' ';
        }
        cout << '\n';
    }

    return 0;
}