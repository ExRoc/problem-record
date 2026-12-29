#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> a(n, vector<int>(m));
        vector<vector<bool>> vis(n, vector<bool>(m));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                cin >> a[i][j];
                if (i == 0 && j == 0) {
                    vis[i][j] = true;
                } else if (i == 0) {
                    vis[i][j] = (vis[i][j - 1] && (a[i][j] == a[0][0]));
                } else if (j == 0) {
                    vis[i][j] = (vis[i - 1][j] && a[i][j] == a[0][0]);
                } else {
                    vis[i][j] = ((vis[i - 1][j] || vis[i][j - 1]) &&
                                 (a[i][j] == a[0][0]));
                }
            }
        }
        if (vis[n - 1][m - 1]) {
            cout << "Yes" << '\n';
        } else {
            cout << "No" << '\n';
        }
    }

    return 0;
}