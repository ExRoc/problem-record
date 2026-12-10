#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int maxn = 20000000;
    vector<bool> ans(maxn + 1);
    for (int i = 1; i <= maxn / i; ++i) {
        for (int j = 1; j <= (maxn - i * i) / j; ++j) {
            ans[i * i + j * j] = true;
        }
    }
    int q;
    cin >> q;
    while (q--) {
        int n;
        cin >> n;
        if (ans[n]) {
            cout << "Yes" << '\n';
        } else {
            cout << "No" << '\n';
        }
    }

    return 0;
}