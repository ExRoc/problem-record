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
        int n;
        cin >> n;
        vector<int> a(n + 1);
        vector<int> prefixOr(n + 1);
        for (int i = 1; i <= n; ++i) {
            cin >> a[i];
            prefixOr[i] = prefixOr[i - 1] | a[i];
        }
        vector<int> suffixOr(n + 1);
        suffixOr[n] = a[n];
        for (int i = n - 1; i >= 1; --i) {
            suffixOr[i] = suffixOr[i + 1] | a[i];
        }
        vector<vector<int>> next1(30, vector<int>(n + 1));
        vector<vector<int>> pre1(30, vector<int>(n + 1, 0));
        for (int i = 0; i < 30; ++i) {
            for (int j = n; j >= 1; --j) {
                if (((a[j] >> i) & 1) == 1) {
                    next1[i][j] = j;
                } else {
                    if (j == n) {
                        next1[i][j] = n + 1;
                    } else {
                        next1[i][j] = next1[i][j + 1];
                    }
                }
            }
            for (int j = 1; j <= n; ++j) {
                if (((a[j] >> i) & 1) == 1) {
                    pre1[i][j] = j;
                } else {
                    pre1[i][j] = pre1[i][j - 1];
                }
            }
        }
        int ans = 0;
        for (int i = 1; i <= n - 2; ++i) {
            int maxNext1 = i;
            int minPre1 = n + 1;
            int tmp = 0;
            for (int j = 29; j >= 0; --j) {
                if (((prefixOr[i] >> j) & 1) == 0) {
                    continue;
                }
                if (next1[j][i + 1] >= min(minPre1, pre1[j][n]) ||
                    pre1[j][n] <= max(maxNext1, next1[j][i + 1])) {
                    continue;
                }
                minPre1 = min(minPre1, pre1[j][n]);
                maxNext1 = max(maxNext1, next1[j][i + 1]);
                tmp |= 1 << j;
            }
            ans = max(ans, tmp);
        }
        cout << ans << '\n';
    }

    return 0;
}