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
    vector<string> ans(n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            ans[i] += '0';
        }
    }
    int idx = 0;
    for (int i = 0; i < n; ++i) {
        int a;
        cin >> a;
        for (int j = 0; j < a; ++j) {
            ans[i][idx] = '1';
            idx = (idx + 1) % m;
        }
    }
    for (int i = 0; i < n; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}