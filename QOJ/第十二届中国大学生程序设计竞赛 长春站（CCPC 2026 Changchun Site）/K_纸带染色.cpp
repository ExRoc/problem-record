#include <bits/stdc++.h>
using namespace std;

struct Op {
    int idx, o, x;

    Op() {}

    Op(int idx, int o, int x) : idx(idx), o(o), x(x) {}

    bool operator<(const Op&) const { return false; }
};

struct Ask {
    int idx, l, r;

    Ask() {}

    Ask(int idx, int l, int r) : idx(idx), l(l), r(r) {}

    bool operator<(const Ask& other) const { return r < other.r; }
};

template <class T>
struct FenwickTree {
   public:
    FenwickTree() : n_(0) {}
    explicit FenwickTree(int n) : n_(n), data_(n) {}

    void Add(int p, T x) {
        assert(0 <= p && p < n_);
        ++p;
        while (p <= n_) {
            data_[p - 1] += x;
            p += p & -p;
        }
    }

    T Sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        return Sum(r) - Sum(l);
    }

    void Clear() { fill(data_.begin(), data_.end(), T{}); }

    void Swap(FenwickTree& other) noexcept {
        swap(n_, other.n_);
        swap(data_, other.data_);
    }

   private:
    int n_;
    vector<T> data_;

    T Sum(int r) const {
        T s = 0;
        while (r > 0) {
            s += data_[r - 1];
            r -= r & -r;
        }
        return s;
    }
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    vector<int> sand;
    vector<Op> ops(m + 1);
    for (int i = 1; i <= m; ++i) {
        ops[i].idx = i;
        cin >> ops[i].o >> ops[i].x;
        sand.push_back(ops[i].x);
        sand.push_back(max(1, ops[i].x - 1));
        sand.push_back(min(n, ops[i].x + 1));
    }
    sort(sand.begin(), sand.end());
    sand.erase(unique(sand.begin(), sand.end()), sand.end());
    n = sand.size();
    for (int i = 1; i <= m; ++i) {
        ops[i].x =
            lower_bound(sand.begin(), sand.end(), ops[i].x) - sand.begin() + 1;
    }
    vector<Ask> asks(q);
    for (int i = 0; i < q; ++i) {
        asks[i].idx = i;
        cin >> asks[i].l >> asks[i].r;
    }
    sort(asks.begin(), asks.end());
    deque<Op> que;
    FenwickTree<int> sum(m + 1);
    vector<int> ans(q);
    int opIdx = 1;
    for (const Ask& ask : asks) {
        while (opIdx <= m && opIdx <= ask.r) {
            const Op& op = ops[opIdx];
            if (op.o == 0) {
                while (!que.empty() && que.front().o == 0 &&
                       que.front().x <= op.x) {
                    sum.Add(que.front().idx, -1);
                    que.pop_front();
                }
                Op lastROp(-1, -1, -1);
                while (!que.empty() && que.front().o == 1 &&
                       que.front().x <= op.x) {
                    sum.Add(que.front().idx, -1);
                    lastROp = que.front();
                    que.pop_front();
                }
                if (lastROp.idx != -1) {
                    int rr;
                    if (que.empty()) {
                        rr = n + 1;
                    } else {
                        rr = que.front().x;
                    }
                    if (op.x + 1 < rr) {
                        sum.Add(lastROp.idx, 1);
                        que.push_front(Op(lastROp.idx, 1, op.x + 1));
                    }
                }
                sum.Add(op.idx, 1);
                que.push_front(op);
            } else {
                while (!que.empty() && que.back().o == 1 &&
                       que.back().x >= op.x) {
                    sum.Add(que.back().idx, -1);
                    que.pop_back();
                }
                Op lastLOp(-1, -1, -1);
                while (!que.empty() && que.back().o == 0 &&
                       que.back().x >= op.x) {
                    sum.Add(que.back().idx, -1);
                    lastLOp = que.back();
                    que.pop_back();
                }
                if (lastLOp.idx != -1) {
                    int ll;
                    if (que.empty()) {
                        ll = 0;
                    } else {
                        ll = que.back().x;
                    }
                    if (op.x - 1 > ll) {
                        sum.Add(lastLOp.idx, 1);
                        que.push_back(Op(lastLOp.idx, 0, op.x - 1));
                    }
                }
                sum.Add(op.idx, 1);
                que.push_back(op);
            }
            ++opIdx;
        }
        ans[ask.idx] = sum.Sum(ask.l, ask.r + 1);
    }
    for (int i = 0; i < q; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}