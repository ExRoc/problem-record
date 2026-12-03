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
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    vector<int> cnt(n);
    for (int i = 0; i < m; ++i) {
        int b;
        cin >> b;
        for (int j = 0; j < n; ++j) {
            if (a[j] <= b) {
                ++cnt[j];
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        if (cnt[i] == 0) {
            cout << "YES" << '\n';
            return 0;
        }
    }
    cout << "NO" << '\n';

    return 0;
}