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
        vector<long long> a(n);
        vector<long long> sum(n);
        vector<long long> lsum(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            if (i == 0) {
                sum[i] = a[i];
            } else {
                sum[i] = sum[i - 1] + a[i];
            }
        }
        for (int i = 0; i < n; ++i) {
            if (i == 0) {
                lsum[i] = a[i];
            } else {
                lsum[i] = lsum[i - 1] + a[n - i];
            }
        }
        long long ans = a[n - 1] * (n - 1) + a[0] * n;
        for (int i = 1; i < n; ++i) {
            long long tmp = sum[i] + sum[i - 1];
            tmp += a[i] * (n - i - 1) + a[i - 1] * (n - i - 1);
            ans = min(ans, tmp);
        }
        for (int j = 1; j < n; ++j) {
            long long tmp = lsum[j] + lsum[j - 1];
            tmp += a[n - j] * (n - j - 1) + a[(n - j + 1) % n] * (n - j - 1);
            ans = min(ans, tmp);
        }
        cout << ans << '\n';
    }

    return 0;
}