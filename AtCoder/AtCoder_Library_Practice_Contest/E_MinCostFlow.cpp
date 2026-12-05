#include <bits/stdc++.h>
using namespace std;

// 时间复杂度 O(FE log V)
// 若求最大费用进行偏移，最大边权变为 C = maxCost + 1
// 答案总费用上界 F * V * maxCost（流量 * 路径最大长度 * 最大单边费用）
template <class Cap, class Cost>
class MCFGraph {
   public:
    MCFGraph() {}
    explicit MCFGraph(int n) : n_(n) {}

    int AddEdge(int from, int to, Cap cap, Cost cost) {
        assert(0 <= from && from < n_);
        assert(0 <= to && to < n_);
        assert(0 <= cap);
        assert(0 <= cost);
        int m = (int)edges_.size();
        edges_.push_back({from, to, cap, 0, cost});
        return m;
    }

    struct Edge {
        int from, to;
        Cap cap, flow;
        Cost cost;
    };

    Edge GetEdge(int i) {
        assert(0 <= i && i < (int)edges_.size());
        return edges_[i];
    }

    vector<Edge> Edges() { return edges_; }

    pair<Cap, Cost> Flow(int s, int t) {
        return Flow(s, t, numeric_limits<Cap>::max());
    }

    pair<Cap, Cost> Flow(int s, int t, Cap flow_limit) {
        return Slope(s, t, flow_limit).back();
    }

    vector<pair<Cap, Cost>> Slope(int s, int t) {
        return Slope(s, t, numeric_limits<Cap>::max());
    }

    vector<pair<Cap, Cost>> Slope(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < n_);
        assert(0 <= t && t < n_);
        assert(s != t);

        vector<vector<InternalEdge>> g(n_);
        vector<int> edge_idx(edges_.size());
        for (int i = 0; i < (int)edges_.size(); i++) {
            const auto& e = edges_[i];
            edge_idx[i] = (int)g[e.from].size();
            g[e.from].push_back(
                {e.to, (int)g[e.to].size(), e.cap - e.flow, e.cost});
            g[e.to].push_back(
                {e.from, (int)g[e.from].size() - 1, e.flow, -e.cost});
        }

        auto result = RunSlope(g, s, t, flow_limit);

        for (int i = 0; i < (int)edges_.size(); i++) {
            const auto& e = edges_[i];
            edges_[i].flow = e.cap - g[e.from][edge_idx[i]].cap;
        }

        return result;
    }

   private:
    int n_ = 0;
    vector<Edge> edges_;

    struct InternalEdge {
        int to, rev;
        Cap cap;
        Cost cost;
    };

    struct Q {
        Cost key;
        int to;
        bool operator<(Q r) const { return key > r.key; }
    };

    bool DualRef(vector<vector<InternalEdge>>& g, int s, int t,
                 vector<pair<Cost, Cost>>& dual_dist, vector<int>& prev_v,
                 vector<int>& prev_e) {
        vector<bool> vis(n_);
        vector<int> que_min;
        vector<Q> que;
        size_t heap_r = 0;

        for (int i = 0; i < n_; i++) {
            dual_dist[i].second = numeric_limits<Cost>::max();
        }
        fill(vis.begin(), vis.end(), false);
        que_min.clear();
        que.clear();

        dual_dist[s].second = 0;
        que_min.push_back(s);
        while (!que_min.empty() || !que.empty()) {
            int v;
            if (!que_min.empty()) {
                v = que_min.back();
                que_min.pop_back();
            } else {
                while (heap_r < que.size()) {
                    heap_r++;
                    push_heap(que.begin(), que.begin() + heap_r);
                }
                v = que.front().to;
                pop_heap(que.begin(), que.end());
                que.pop_back();
                heap_r--;
            }
            if (vis[v]) {
                continue;
            }
            vis[v] = true;
            if (v == t) {
                break;
            }
            Cost dual_v = dual_dist[v].first;
            Cost dist_v = dual_dist[v].second;
            for (int i = 0; i < (int)g[v].size(); i++) {
                const auto& e = g[v][i];
                if (!e.cap) {
                    continue;
                }
                Cost cost = e.cost - dual_dist[e.to].first + dual_v;
                if (dual_dist[e.to].second - dist_v > cost) {
                    Cost dist_to = dist_v + cost;
                    dual_dist[e.to].second = dist_to;
                    prev_v[e.to] = v;
                    prev_e[e.to] = i;
                    if (dist_to == dist_v) {
                        que_min.push_back(e.to);
                    } else {
                        que.push_back(Q{dist_to, e.to});
                    }
                }
            }
        }
        if (!vis[t]) {
            return false;
        }

        for (int v = 0; v < n_; v++) {
            if (!vis[v]) {
                continue;
            }
            dual_dist[v].first -= dual_dist[t].second - dual_dist[v].second;
        }
        return true;
    }

    vector<pair<Cap, Cost>> RunSlope(vector<vector<InternalEdge>>& g, int s,
                                     int t, Cap flow_limit) {
        vector<pair<Cost, Cost>> dual_dist(n_);
        vector<int> prev_v(n_);
        vector<int> prev_e(n_);

        Cap flow = 0;
        Cost cost = 0, prev_cost_per_flow = -1;
        vector<pair<Cap, Cost>> result = {{Cap(0), Cost(0)}};
        while (flow < flow_limit) {
            if (!DualRef(g, s, t, dual_dist, prev_v, prev_e)) {
                break;
            }
            Cap c = flow_limit - flow;
            for (int v = t; v != s; v = prev_v[v]) {
                c = min(c, g[prev_v[v]][prev_e[v]].cap);
            }
            for (int v = t; v != s; v = prev_v[v]) {
                auto& e = g[prev_v[v]][prev_e[v]];
                e.cap -= c;
                g[v][e.rev].cap += c;
            }
            Cost d = -dual_dist[s].first;
            flow += c;
            cost += c * d;
            if (prev_cost_per_flow == d) {
                result.pop_back();
            }
            result.push_back({flow, cost});
            prev_cost_per_flow = d;
        }
        return result;
    }
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;
    int s = 2 * N;
    int t = 2 * N + 1;
    vector<vector<long long>> A(N, vector<long long>(N));
    MCFGraph<int, long long> G1(2 * N + 2), G2(2 * N + 2);
    long long costLimit = 1000000001;
    vector<vector<int>> edgeIdxs(N, vector<int>(N));
    for (int i = 0; i < N; ++i) {
        G1.AddEdge(s, i, K, 0);
        G1.AddEdge(i + N, t, K, 0);
        G2.AddEdge(s, i, K, 0);
        G2.AddEdge(i + N, t, K, 0);
        for (int j = 0; j < N; ++j) {
            cin >> A[i][j];
            G1.AddEdge(i, j + N, 1, costLimit - A[i][j]);
            edgeIdxs[i][j] = G2.AddEdge(i, j + N, 1, costLimit - A[i][j]);
        }
    }
    vector<pair<int, long long>> results = G1.Slope(s, t);
    pair<int, long long> finalResult = results[0];
    for (pair<int, long long> result : results) {
        if (result.first * costLimit - result.second >
            finalResult.first * costLimit - finalResult.second) {
            finalResult = result;
        }
    }
    auto [flow, cost] = G2.Flow(s, t, finalResult.first);
    cout << flow * costLimit - cost << '\n';
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (G2.GetEdge(edgeIdxs[i][j]).flow == 1) {
                cout << 'X';
            } else {
                cout << '.';
            }
        }
        cout << '\n';
    }

    return 0;
}