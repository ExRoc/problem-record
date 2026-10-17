#include <bits/stdc++.h>
using namespace std;

bool judge(int n, double l, double v1, double v2, int k, double t) {
    while (true) {
        if (t >= l / v1) {
            return true;
        }
        double x = (v1 * v2 * t - v2 * l) / (v1 - v2);
        if (x > l) {
            return false;
        }
        double t1 = x / v2;
        t -= t1;
        if (t < 0) {
            return false;
        }
        n = max(n - k, 0);
        if (n == 0) {
            break;
        }
        double t2 = (x - x / v2 * v1) / (v1 + v2);
        t -= t2;
        if (t < 0) {
            return false;
        }
        l -= (t1 + t2) * v1;
    }
    return t >= 0;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    double l, v1, v2;
    cin >> n >> l >> v1 >> v2 >> k;
    double high = l / v1;
    double low = 0;
    const double eps = 1e-6;
    while (high - low > eps) {
        double mid = (high + low) / 2;
        if (judge(n, l, v1, v2, k, mid)) {
            high = mid;
        } else {
            low = mid;
        }
    }
    printf("%.10lf\n", high);

    return 0;
}