#include <bits/stdc++.h>
using namespace std;

int getId(int x, int y, int m) { return x * m + y; }

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int nm = n * m;
    vector<long long> a(nm);
    for (int i = 0; i < nm; ++i) {
        cin >> a[i];
    }
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        ans += a[getId(i, 0, m)];
    }
    for (int j = 1; j < m; ++j) {
        long long sum = 0;
        for (int i = 0; i < n; ++i) {
            sum += a[getId(i, j - 1, m)];
            ans += max(a[getId(i, j, m)] - sum, 0LL);
            sum = max(sum - a[getId(i, j, m)], 0LL);
        }
    }
    cout << ans << '\n';

    return 0;
}