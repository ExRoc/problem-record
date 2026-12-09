#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int maxn = 1 << 7;
    const int INF = 0x3f3f3f3f;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        int orSum = 0;
        vector<int> cnt(maxn);
        for (int i = 1; i <= n; ++i) {
            int a;
            cin >> a;
            ++cnt[a];
            orSum |= a;
        }
        vector<int> cntb(7), orX(7);
        vector<int> dp(maxn, INF);
        dp[0] = 0;
        for (int i = 1; i < maxn; ++i) {
            if (cnt[i] == 0) {
                continue;
            }
            for (int j = 0; j < 7; ++j) {
                if (((i >> j) & 1) == 1) {
                    cntb[j] += cnt[i];
                    orX[j] |= i;
                }
            }
            for (int j = 0; j < maxn; ++j) {
                dp[i | j] = min(dp[i | j], dp[j] + 1);
            }
        }
        int ans = 0;
        for (int b = 0; b < 7; ++b) {
            if (((orSum >> b) & 1) == 0) {
                continue;
            }
            for (int m = 0; m < maxn; ++m) {
                if (((m >> b) & 1) == 1) {
                    continue;
                }
                if (((orX[b] | m) >> (b + 1)) != (orSum >> (b + 1))) {
                    continue;
                }
                ans = max(ans, n - (cntb[b] + dp[m]));
            }
        }
        cout << ans << '\n';
    }

    return 0;
}