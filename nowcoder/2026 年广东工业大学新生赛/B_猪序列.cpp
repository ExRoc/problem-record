#include <bits/stdc++.h>
using namespace std;

int id(int x, int y, int n) { return x * n + y; }

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    vector<int> s(n * n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        s[id(i, i, n)] = a[i];
    }
    for (int l = 0; l < n; ++l) {
        for (int r = l + 1; r < n; r += 2) {
            int d = r - l;
            int tmp = a[l];
            for (int rr = r; rr < n; rr += d) {
                tmp += a[rr];
                s[id(l, rr, n)] = max(s[id(l, rr, n)], tmp);
                d <<= 1;
            }
        }
    }
    long long ans = 0;
    for (int r = 0; r < n; ++r) {
        for (int l = r; l >= 0; --l) {
            if (r - 1 >= l) {
                s[id(l, r, n)] = max(s[id(l, r, n)], s[id(l, r - 1, n)]);
            }
            if (l + 1 <= r) {
                s[id(l, r, n)] = max(s[id(l, r, n)], s[id(l + 1, r, n)]);
            }
            ans ^= 1LL * s[id(l, r, n)] * (l + 1) * (r + 1);
        }
    }
    cout << ans << '\n';

    return 0;
}