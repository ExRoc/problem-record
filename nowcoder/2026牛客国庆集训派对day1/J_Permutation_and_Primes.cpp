#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<vector<int>> ans = {
        {1},
        {1, 2},
        {1, 2, 3},
        {1, 2, 3, 4},
        {1, 4, 3, 2, 5},
        {1, 4, 3, 2, 5, 6},
        {1, 2, 5, 6, 3, 4, 7},
        {1, 2, 3, 4, 7, 6, 5, 8},
    };
    vector<int> d = {5, -3, 5, -3, -3, 5, -3, 5};
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        if (n <= 8) {
            for (int i = 0; i < n; ++i) {
                cout << ans[n - 1][i] << ' ';
            }
            cout << '\n';
            continue;
        }
        int m = n % 8;
        if (m == 0) {
            m = 8;
        }
        for (int x : ans[m - 1]) {
            cout << x << ' ';
        }
        int dIdx = 0;
        int x = ans[m - 1].back();
        for (int i = m + 1; i <= n; ++i) {
            x += d[dIdx];
            dIdx = (dIdx + 1) % 8;
            cout << x << ' ';
        }
        cout << '\n';
    }

    return 0;
}