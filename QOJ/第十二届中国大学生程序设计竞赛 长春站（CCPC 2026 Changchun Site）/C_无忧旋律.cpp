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
        int n, k;
        cin >> n >> k;
        vector<int> dCnt(k, 0);
        for (int i = 0; i < n; ++i) {
            int b;
            cin >> b;
            if (b <= k) {
                ++dCnt[((i % k - (b - 1)) % k + k) % k];
            }
        }
        int ans = n;
        for (int i = 0; i < k; ++i) {
            ans = min(ans, n - dCnt[i]);
        }
        cout << ans << '\n';
    }

    return 0;
}