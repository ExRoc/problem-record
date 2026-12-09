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
        int n;
        string s;
        cin >> n >> s;
        int ans = n;
        for (int i = 1; i < n; ++i) {
            if (s[i - 1] != s[i]) {
                ans = i;
                break;
            }
        }
        cout << ans << '\n';
    }

    return 0;
}