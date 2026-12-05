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
        long long n;
        cin >> n;
        long long three = 1;
        long long ans = 0;
        long long x = 0;
        while (n != 0) {
            for (int i = 0; i < n % 3; ++i) {
                ans += three * 3 + x * (three / 3);
            }
            n /= 3;
            three *= 3;
            ++x;
        }
        cout << ans << '\n';
    }

    return 0;
}