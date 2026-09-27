#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long x, y, z;
    cin >> x >> y >> z;
    long long ans = 0;
    for (long long i = x; i <= y; ++i) {
        ans += i / z;
    }
    cout << ans << '\n';

    return 0;
}