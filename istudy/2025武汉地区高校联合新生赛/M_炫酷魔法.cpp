#include <bits/stdc++.h>
using namespace std;

bool judge(double x, const vector<int>& a, int n) {
    map<int, double> dp;
    dp[0] = 0;
    double dpPre = 0;
    for (int i = 0; i < n; ++i) {
        map<int, double> dpTmp;
        dpTmp[a[i]] = dpPre;
        dpPre = dpPre + a[i] - x;
        for (const auto& [key, value] : dp) {
            int gcd = __gcd(a[i], key);
            if (dpTmp.find(gcd) == dpTmp.end()) {
                dpTmp[gcd] = value;
            } else {
                dpTmp[gcd] = max(dpTmp[gcd], value);
            }
            dpPre = max(dpPre, dpTmp[gcd] + gcd - x);
        }
        swap(dp, dpTmp);
    }
    return dpPre >= 0;
}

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
        vector<int> a(n);
        double high = 1;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            high = max(high, (double)a[i]);
        }
        double low = 1;
        while (high - low > 1e-6) {
            double mid = (high + low) / 2;
            if (judge(mid, a, n)) {
                low = mid;
            } else {
                high = mid;
            }
        }
        printf("%.12lf\n", low);
    }

    return 0;
}