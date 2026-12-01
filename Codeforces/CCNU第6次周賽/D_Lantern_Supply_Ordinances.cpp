#include <bits/stdc++.h>
using namespace std;

struct Lantern {
    int x;
    long long c, p;

    Lantern() : x(-1), c(0), p(0) {}

    Lantern(int x, long long c, long long p) : x(x), c(c), p(p) {}

    bool operator<(const Lantern& other) const { return x < other.x; }
};

struct Interval {
    int L, R;
    long long D;

    Interval() {}

    Interval(int L, int R, long long D) : L(L), R(R), D(D) {}

    bool operator<(const Interval& other) const { return R < other.R; }
};

struct DSU {
    int cnt_;
    vector<int> parent_;

    explicit DSU(int n) : cnt_(n), parent_(n) {
        for (int i = 0; i < n; ++i) {
            parent_[i] = i;
        }
    }

    int Find(int x) {
        return parent_[x] == x ? x : parent_[x] = Find(parent_[x]);
    }

    void Unite(int x, int y) {
        x = Find(x);
        y = Find(y);
        if (x != y) {
            --cnt_;
            parent_[y] = x;
        }
    }

    bool Same(int x, int y) { return Find(x) == Find(y); }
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

    int n, m;
    cin >> n >> m;
    vector<long long> cSum(n + 1);
    vector<Lantern> laterns(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> laterns[i].x >> laterns[i].c >> laterns[i].p;
        cSum[i] = cSum[i - 1] + laterns[i].c;
    }
    vector<Interval> intervals(m);
    for (int i = 0; i < m; ++i) {
        cin >> intervals[i].L >> intervals[i].R >> intervals[i].D;
    }
    sort(intervals.begin(), intervals.end());
    DSU dsu(n + 1);
    long long ans = 0;
    FenwickTree<long long> actCSum(n + 1);
    for (const Interval& interval : intervals) {
        if (interval.D == 0) {
            continue;
        }
        int idxL = lower_bound(laterns.begin(), laterns.end(),
                               Lantern(interval.L, 0, 0)) -
                   laterns.begin();
        int idxR = upper_bound(laterns.begin(), laterns.end(),
                               Lantern(interval.R, 0, 0)) -
                   laterns.begin() - 1;
        if (idxL > idxR || cSum[idxR] - cSum[idxL - 1] < interval.D) {
            cout << -1 << '\n';
            return 0;
        }
        long long D = interval.D - actCSum.Sum(idxL, idxR + 1);
        if (D <= 0) {
            continue;
        }
        for (int idx = dsu.Find(idxR); idx >= idxL; idx = dsu.Find(idx - 1)) {
            long long dTmp = min(laterns[idx].c - actCSum.Sum(idx, idx + 1), D);
            D -= dTmp;
            actCSum.Add(idx, dTmp);
            if (actCSum.Sum(idx, idx + 1) == laterns[idx].c) {
                dsu.Unite(idx - 1, idx);
            }
            ans += dTmp * laterns[idx].p;
            if (D == 0) {
                break;
            }
        }
    }
    cout << ans << '\n';

    return 0;
}