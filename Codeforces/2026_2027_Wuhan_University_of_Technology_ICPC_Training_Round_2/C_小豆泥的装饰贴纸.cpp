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

    int n, q;
    cin >> n >> q;
    FenwickTree<int> sum(n + 2);
    while (q--) {
        int t;
        cin >> t;
        if (t == 1) {
            long long x;
            cin >> x;
            long long high = n + 1;
            long long low = 1;
            while (high - low > 1) {
                long long mid = (high + low) >> 1;
                if ((mid + n) * (n - mid + 1) / 2 >= x) {
                    low = mid;
                } else {
                    high = mid;
                }
            }
            long long len = n - low + 1;
            high = n - len + 1;
            low = 0;
            while (high - low > 1) {
                long long mid = (high + low) >> 1;
                if ((mid + mid + len - 1) * len / 2 >= x) {
                    high = mid;
                } else {
                    low = mid;
                }
            }
            long long a = high;
            long long d = (a + a + len - 1) * len / 2 - x;
            if (d == 0) {
                sum.Add(a, 1);
                sum.Add(a + len, -1);
            } else {
                sum.Add(a - 1, 1);
                sum.Add(a - 1 + d, -1);
                sum.Add(a + d, 1);
                sum.Add(a + len, -1);
            }
        } else {
            int i;
            cin >> i;
            cout << sum.Sum(0, i + 1) << '\n';
        }
    }

    return 0;
}