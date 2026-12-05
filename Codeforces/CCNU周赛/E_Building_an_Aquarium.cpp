#include <bits/stdc++.h>
using namespace std;

bool judge(const vector<long long>& a, int n, long long h, long long x) {
    long long xSum = 0;
    for (int i = 0; i < n; ++i) {
        xSum += max(0LL, h - a[i]);
    }
    return xSum <= x;
}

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
        long long x;
        cin >> n >> x;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }
        long long low = 1;
        long long high = INT_MAX;
        while (high - low > 1) {
            long long mid = (high + low) >> 1;
            if (judge(a, n, mid, x)) {
                low = mid;
            } else {
                high = mid;
            }
        }
        cout << low << '\n';
    }

    return 0;
}