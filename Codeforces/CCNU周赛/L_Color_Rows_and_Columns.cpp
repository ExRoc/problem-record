#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int INF = 0x3f3f3f3f;
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> dp(k + 1, INF);
        dp[0] = 0;
        for (int i = 0; i < n; ++i) {
            int a, b;
            cin >> a >> b;
            for (int j = k; j >= 0; --j) {
                for (int kk = 0; kk <= a; ++kk) {
                    for (int l = 0; l <= b; ++l) {
                        int v = kk * b + l * a - kk * l;
                        int w = kk + l;
                        if (j >= w) {
                            dp[j] = min(dp[j], dp[j - w] + v);
                        }
                    }
                }
            }
        }
        if (dp[k] == INF) {
            dp[k] = -1;
        }
        cout << dp[k] << '\n';
    }

    return 0;
}
