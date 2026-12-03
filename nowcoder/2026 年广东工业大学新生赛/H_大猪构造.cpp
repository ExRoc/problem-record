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
        long long n;
        long long k;
        cin >> n >> k;
        if (k < n || k > n * n || (k - n) % 2 != 0) {
            cout << -1 << '\n';
            continue;
        }
        int mid = n;
        for (int i = 0; i <= n; ++i) {
            if (1LL * i * i + (n - i) <= k) {
                mid = n - i;
            }
        }
        vector<int> ans(n * 2 + 1);
        for (int i = 1; i <= mid; ++i) {
            ans[i * 2 - 1] = i;
            ans[i * 2] = i;
        }
        for (int i = mid + 1; i <= n; ++i) {
            ans[mid + i] = ans[i + n] = i;
        }
        long long top = (k - 1LL * (n - mid) * (n - mid) - mid) / 2;
        for (int i = 0; i < top; ++i) {
            swap(ans[mid * 2 + i], ans[mid * 2 + i + 1]);
        }
        for (int i = 1; i <= n * 2; ++i) {
            cout << ans[i] << ' ';
        }
        cout << '\n';
    }

    return 0;
}