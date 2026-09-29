#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int last = 0;
    int ans = 0;
    for (int i = 1; i <= n; ++i) {
        int sum = 0;
        for (int j = 0; j < m; ++j) {
            int a;
            cin >> a;
            sum += a;
        }
        if (sum < last) {
            ++ans;
        }
        last = sum;
    }
    cout << ans << '\n';

    return 0;
}
