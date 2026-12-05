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
        int n, x, y;
        cin >> n >> x >> y;
        long long ans = 0;
        map<pair<int, int>, int> cnt;
        for (int i = 0; i < n; ++i) {
            int a;
            cin >> a;
            ans += cnt[make_pair((x - a % x) % x, a % y)];
            ++cnt[make_pair(a % x, a % y)];
        }
        cout << ans << '\n';
    }

    return 0;
}