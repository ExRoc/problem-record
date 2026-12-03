#include <bits/stdc++.h>
using namespace std;

class DSU {
   public:
    explicit DSU(int n) : parent_(n) {
        for (int i = 0; i < n; ++i) {
            parent_[i] = i;
        }
    }

    int Find(int x) {
        if (parent_[x] != x) {
            parent_[x] = Find(parent_[x]);
        }
        return parent_[x];
    }

    void Unite(int x, int y) {
        x = Find(x);
        y = Find(y);
        if (x != y) {
            parent_[y] = x;
        }
    }

    bool Same(int x, int y) { return Find(x) == Find(y); }

   private:
    vector<int> parent_;
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, m, r;
        cin >> n >> m >> r;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }
        sort(a.begin(), a.end());
        DSU dsu(n);
        for (int i = 1; i < n; ++i) {
            if (a[i] - a[i - 1] <= r) {
                dsu.Unite(i, i - 1);
            }
        }
        int minB = INT_MAX, maxB = INT_MIN;
        for (int i = 0; i < m; ++i) {
            int b;
            cin >> b;
            minB = min(minB, b);
            maxB = max(maxB, b);
        }
        bool flag = false;
        for (int i = 0; i < n; ++i) {
            int lBound = a[i] - r;
            int rBound = a[dsu.Find(i)] + r;
            if (lBound <= minB && rBound >= maxB) {
                flag = true;
                break;
            }
        }
        if (flag) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    }

    return 0;
}