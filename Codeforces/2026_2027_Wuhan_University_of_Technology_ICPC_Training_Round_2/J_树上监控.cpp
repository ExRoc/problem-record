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
        int n;
        cin >> n;
        vector<int> deg(n + 1);
        for (int i = 1; i < n; ++i) {
            int u, v;
            cin >> u >> v;
            ++deg[u];
            ++deg[v];
        }
        if (n == 2) {
            cout << 2 << '\n';
            continue;
        }
        vector<int> degCnt(4);
        for (int i = 1; i <= n; ++i) {
            if (deg[i] <= 2) {
                ++degCnt[deg[i]];
            } else {
                ++degCnt[3];
            }
        }
        if (degCnt[3] != 0) {
            if (degCnt[3] == 1) {
                cout << 1 << '\n';
            } else {
                cout << 0 << '\n';
            }
            continue;
        }
        cout << degCnt[2] << '\n';
    }

    return 0;
}