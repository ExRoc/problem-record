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
        cin >> n;
        int ans = 0;
        while (n != 0) {
            ++ans;
            ans += 1 - (n & 1);
            n >>= 1;
        }
        cout << ans << '\n';
    }

    return 0;
}