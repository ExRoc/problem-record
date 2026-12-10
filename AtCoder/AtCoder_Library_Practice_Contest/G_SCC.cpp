#include <bits/stdc++.h>
using namespace std;

class SccGraph {
   public:
    SccGraph() : n_(0) {}
    explicit SccGraph(int n) : n_(n), g_(n) {}

    int NumVertices() const { return n_; }

    void AddEdge(int from, int to) {
        assert(0 <= from && from < n_);
        assert(0 <= to && to < n_);
        g_[from].push_back(to);
    }

    pair<int, vector<int>> SccIds() {
        int now_ord = 0, group_num = 0;
        vector<int> visited, low(n_), ord(n_, -1), ids(n_);
        visited.reserve(n_);
        for (int i = 0; i < n_; i++) {
            if (ord[i] == -1) {
                Dfs(i, now_ord, group_num, ord, low, ids, visited);
            }
        }
        for (auto& x : ids) {
            x = group_num - 1 - x;
        }
        return {group_num, ids};
    }

    vector<vector<int>> Scc() {
        auto ids = SccIds();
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
    vector<vector<int>> g_;

    void Dfs(int v, int& now_ord, int& group_num, vector<int>& ord,
             vector<int>& low, vector<int>& ids, vector<int>& visited) {
        low[v] = ord[v] = now_ord++;
        visited.push_back(v);
        for (int to : g_[v]) {
            if (ord[to] == -1) {
                Dfs(to, now_ord, group_num, ord, low, ids, visited);
                low[v] = min(low[v], low[to]);
            } else {
                low[v] = min(low[v], ord[to]);
            }
        }
        if (low[v] == ord[v]) {
            while (true) {
                int u = visited.back();
                visited.pop_back();
                ord[u] = n_;
                ids[u] = group_num;
                if (u == v) {
                    break;
                }
            }
            group_num++;
        }
    }
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    SccGraph G(N);
    for (int i = 0; i < M; ++i) {
        int a, b;
        cin >> a >> b;
        G.AddEdge(a, b);
    }
    vector<vector<int>> scc = G.Scc();
    cout << scc.size() << '\n';
    for (vector<int>& oneScc : scc) {
        cout << oneScc.size() << ' ';
        for (int x : oneScc) {
            cout << x << ' ';
        }
        cout << '\n';
    }

    return 0;
}