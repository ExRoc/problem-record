#include <bits/stdc++.h>
using namespace std;

template <class Cap>
class MfGraph {
   public:
    MfGraph() : n_(0) {}
    explicit MfGraph(int n) : n_(n), g_(n) {}

    int AddEdge(int from, int to, Cap cap) {
        assert(0 <= from && from < n_);
        assert(0 <= to && to < n_);
        assert(0 <= cap);
        int m = (int)pos_.size();
        pos_.push_back({from, (int)g_[from].size()});
        int from_id = (int)g_[from].size();
        int to_id = (int)g_[to].size();
        if (from == to) {
            to_id++;
        }
        g_[from].push_back(InternalEdge{to, to_id, cap});
        g_[to].push_back(InternalEdge{from, from_id, 0});
        return m;
    }

    struct Edge {
        int from, to;
        Cap cap, flow;
    };

    Edge GetEdge(int i) {
        assert(0 <= i && i < (int)pos_.size());
        auto e = g_[pos_[i].first][pos_[i].second];
        auto re = g_[e.to][e.rev];
        return Edge{pos_[i].first, e.to, e.cap + re.cap, re.cap};
    }

    vector<Edge> Edges() {
        vector<Edge> result;
        for (int i = 0; i < (int)pos_.size(); i++) {
            result.push_back(GetEdge(i));
        }
        return result;
    }

    void ChangeEdge(int i, Cap new_cap, Cap new_flow) {
        assert(0 <= i && i < (int)pos_.size());
        assert(0 <= new_flow && new_flow <= new_cap);
        auto& e = g_[pos_[i].first][pos_[i].second];
        auto& re = g_[e.to][e.rev];
        e.cap = new_cap - new_flow;
        re.cap = new_flow;
    }

    Cap Flow(int s, int t) { return Flow(s, t, numeric_limits<Cap>::max()); }

    Cap Flow(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < n_);
        assert(0 <= t && t < n_);
        assert(s != t);

        vector<int> level(n_);
        vector<int> iter(n_);

        Cap flow = 0;
        while (flow < flow_limit) {
            if (!Bfs(s, t, level)) {
                break;
            }
            fill(iter.begin(), iter.end(), 0);
            Cap f = Dfs(t, flow_limit - flow, s, level, iter);
            if (f == 0) {
                break;
            }
            flow += f;
        }
        return flow;
    }

    vector<bool> MinCut(int s) {
        vector<bool> visited(n_);
        queue<int> que;
        que.push(s);
        while (!que.empty()) {
            int p = que.front();
            que.pop();
            visited[p] = true;
            for (auto e : g_[p]) {
                if (e.cap && !visited[e.to]) {
                    visited[e.to] = true;
                    que.push(e.to);
                }
            }
        }
        return visited;
    }

   private:
    struct InternalEdge {
        int to, rev;
        Cap cap;
    };

    bool Bfs(int s, int t, vector<int>& level) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> que;
        que.push(s);
        while (!que.empty()) {
            int v = que.front();
            que.pop();
            for (auto e : g_[v]) {
                if (e.cap == 0 || level[e.to] >= 0) {
                    continue;
                }
                level[e.to] = level[v] + 1;
                if (e.to == t) {
                    return true;
                }
                que.push(e.to);
            }
        }
        return false;
    }

    Cap Dfs(int v, Cap up, int s, vector<int>& level, vector<int>& iter) {
        if (v == s) {
            return up;
        }
        Cap res = 0;
        int level_v = level[v];
        for (int& i = iter[v]; i < (int)g_[v].size(); i++) {
            InternalEdge& e = g_[v][i];
            if (level_v <= level[e.to] || g_[e.to][e.rev].cap == 0) {
                continue;
            }
            Cap d =
                Dfs(e.to, min(up - res, g_[e.to][e.rev].cap), s, level, iter);
            if (d <= 0) {
                continue;
            }
            g_[v][i].cap += d;
            g_[e.to][e.rev].cap -= d;
            res += d;
            if (res == up) {
                return res;
            }
        }
        level[v] = n_;
        return res;
    }

    int n_;
    vector<pair<int, int>> pos_;
    vector<vector<InternalEdge>> g_;
};

typedef MfGraph<int> mfGraph;

int id(int x, int y, int n, int m) { return x * m + y; }

bool in(int x, int y, int n, int m) {
    return x >= 0 && x < n && y >= 0 && y < m;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    int s = N * M;
    int t = s + 1;
    vector<string> S(N);
    mfGraph G(N * M + 2);
    const vector<vector<int>> dir{{-1, 0}, {1, 0}, {0, 1}, {0, -1}};
    vector<int> midEdgeIdxs;
    for (int i = 0; i < N; ++i) {
        cin >> S[i];
        for (int j = 0; j < M; ++j) {
            if (S[i][j] == '#') {
                continue;
            }
            if ((i + j) % 2 == 1) {
                G.AddEdge(id(i, j, N, M), t, 1);
                continue;
            }
            G.AddEdge(s, id(i, j, N, M), 1);
            for (int k = 0; k < 4; ++k) {
                int x = i + dir[k][0];
                int y = j + dir[k][1];
                if (!in(x, y, N, M) || S[x][y] == '#') {
                    continue;
                }
                midEdgeIdxs.push_back(
                    G.AddEdge(id(i, j, N, M), id(x, y, N, M), 1));
            }
        }
    }
    cout << G.Flow(s, t) << '\n';
    for (int midEdgeIdx : midEdgeIdxs) {
        mfGraph::Edge edge = G.GetEdge(midEdgeIdx);
        if (edge.flow == 1) {
            int x1 = edge.from / M;
            int y1 = edge.from % M;
            int x2 = edge.to / M;
            int y2 = edge.to % M;
            if (x1 != x2) {
                S[x1][y1] = 'v';
                S[x2][y2] = '^';
                if (x1 > x2) {
                    swap(S[x1][y1], S[x2][y2]);
                }
            } else {
                S[x1][y1] = '>';
                S[x2][y2] = '<';
                if (y1 > y2) {
                    swap(S[x1][y1], S[x2][y2]);
                }
            }
        }
    }
    for (int i = 0; i < N; ++i) {
        cout << S[i] << '\n';
    }

    return 0;
}