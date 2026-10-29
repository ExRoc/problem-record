#include <bits/stdc++.h>
using namespace std;

struct Ask {
    int x, y, z;

    Ask() {}

    Ask(int x, int y, int z) : x(x), y(y), z(z) {}

    bool operator<(const Ask& other) const { return false; }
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
        int n, m, k;
        cin >> n >> m >> k;
        vector<Ask> asks(m);
        vector<int> ans(n + 1);
        for (int i = 0; i < m; ++i) {
            cin >> asks[i].x >> asks[i].y >> asks[i].z;
            ans[asks[i].x] |= asks[i].z;
            ans[asks[i].y] |= asks[i].z;
        }
        bool flag = true;
        for (int i = 0; i < m; ++i) {
            if ((ans[asks[i].x] & ans[asks[i].y]) != asks[i].z) {
                flag = false;
                break;
            }
        }
        if (!flag) {
            cout << -1 << '\n';
            continue;
        }
        long long sum = 0;
        for (int i = 1; i <= n; ++i) {
            sum += ans[i];
        }
        cout << sum << '\n';
    }

    return 0;
}