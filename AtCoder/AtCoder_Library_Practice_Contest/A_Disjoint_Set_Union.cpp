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

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;
    DSU dsu(N);
    while (Q--) {
        int cmd, u, v;
        cin >> cmd >> u >> v;
        if (cmd == 0) {
            dsu.Merge(u, v);
        } else {
            cout << dsu.Same(u, v) << '\n';
        }
    }

    return 0;
}