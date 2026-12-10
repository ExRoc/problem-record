#include <bits/stdc++.h>
using namespace std;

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
        if (k > ((n - 1) / 2) * ((m - 1) / 2)) {
            cout << "No" << '\n';
            continue;
        }
        int idx = n * m;
        vector<vector<int>> ans(n, vector<int>(m));
        for (int i = 1; i < n - 1; i += 2) {
            for (int j = 1; j < m - 1; j += 2) {
                if (k > 0) {
                    ans[i][j] = idx--;
                    --k;
                }
            }
        }
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (ans[i][j] == 0) {
                    ans[i][j] = idx--;
                }
            }
        }
        cout << "Yes" << '\n';
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                cout << ans[i][j] << ' ';
            }
            cout << '\n';
        }
    }

    return 0;
}