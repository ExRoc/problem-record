#include <bits/stdc++.h>
using namespace std;

void dfs(int root, int fa, const vector<vector<int>>& G, vector<int>& cnt,
         long long& ans, int k) {
    for (int pos : G[root]) {
        if (pos == fa) {
            continue;
        }
        dfs(pos, root, G, cnt, ans, k);
        cnt[root] += cnt[pos];
        ans += min(cnt[pos], k - cnt[pos]);
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    k <<= 1;
    vector<int> cnt(n + 1, 0);
    for (int i = 1; i <= k; ++i) {
        int u;
        cin >> u;
        ++cnt[u];
    }
    vector<vector<int>> G(n + 1);
    for (int i = 1; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        G[x].push_back(y);
        G[y].push_back(x);
    }
    long long ans = 0;
    dfs(1, 0, G, cnt, ans, k);
    cout << ans << '\n';

    return 0;
}