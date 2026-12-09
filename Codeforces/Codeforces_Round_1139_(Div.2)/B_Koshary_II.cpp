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
        long long x, k;
        cin >> x >> k;
        long long l, r;
        if (k % 2 == 1) {
            l = k / 2 * 3 + 1;
            r = k / 2 * 5 + 3;
        } else {
            l = k / 2 * 3;
            r = k / 2 * 5;
        }
        if (x >= l && x <= r) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    }

    return 0;
}