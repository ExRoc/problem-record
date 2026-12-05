#include <bits/stdc++.h>
using namespace std;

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

    int N, Q;
    cin >> N >> Q;
    FenwickTree<long long> sum(N);
    for (int i = 0; i < N; ++i) {
        int a;
        cin >> a;
        sum.Add(i, a);
    }
    while (Q--) {
        int cmd;
        cin >> cmd;
        if (cmd == 0) {
            int p, x;
            cin >> p >> x;
            sum.Add(p, x);
        } else {
            int l, r;
            cin >> l >> r;
            cout << sum.Sum(l, r) << '\n';
        }
    }

    return 0;
}