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
        int n, m;
        cin >> n >> m;
        vector<vector<int>> G(n + 1);
        vector<int> degin(n + 1, 0);
        for (int i = 0; i < m; ++i) {
            int l, r;
            cin >> l >> r;
            vector<int> idx(r - l + 1);
            for (int j = 0; j < r - l + 1; ++j) {
                cin >> idx[j];
                if (j > 0) {
                    G[idx[j - 1]].push_back(idx[j]);
                    ++degin[idx[j]];
                }
            }
        }
        priority_queue<int, vector<int>, greater<int>> que;
        for (int i = 1; i <= n; ++i) {
            if (degin[i] == 0) {
                que.push(i);
            }
        }
        int p = 1;
        int left = n;
        vector<int> ans(n + 1);
        while (!que.empty()) {
            int tmp = que.top();
            que.pop();
            ans[tmp] = p++;
            --left;
            for (int pos : G[tmp]) {
                --degin[pos];
                if (degin[pos] == 0) {
                    que.push(pos);
                }
            }
        }
        if (left > 0) {
            cout << -1 << '\n';
            continue;
        }
        for (int i = 1; i <= n; ++i) {
            cout << ans[i] << ' ';
        }
        cout << '\n';
    }

    return 0;
}