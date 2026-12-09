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
        int n;
        cin >> n;
        vector<long long> sum(n + 1);
        for (int i = 1; i <= n; ++i) {
            cin >> sum[i];
            sum[i] += sum[i - 1];
        }
        long long ans = 0;
        map<long long, long long> sumCnt;
        ++sumCnt[sum[1]];
        for (int i = 2; i < n; ++i) {
            if (sum[i] == 0) {
                if (sum[n] - sum[i] == -1) {
                    ans += i - 1;
                } else {
                    ans += sumCnt[sum[i]];
                }
            } else if (sum[n] - sum[i] == 0) {
                ans += sumCnt[sum[i]];
            } else if (sum[n] - sum[i] + 1 != 0 &&
                       sum[i] % (sum[n] - sum[i] + 1) == 0) {
                ans += sumCnt[sum[i] / (sum[n] - sum[i] + 1)];
            }
            ++sumCnt[sum[i]];
        }
        cout << ans << '\n';
    }

    return 0;
}