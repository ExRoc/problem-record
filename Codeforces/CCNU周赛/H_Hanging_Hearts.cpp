#include <bits/stdc++.h>
using namespace std;

void dfs(int root, const vector<vector<int>>& G, vector<int>& dp,
         vector<int>& maxDepth) {
    maxDepth[root] = 0;
    dp[root] = 0;
    for (int pos : G[root]) {
        dfs(pos, G, dp, maxDepth);
        maxDepth[root] = max(maxDepth[root], maxDepth[pos]);
        dp[root] += dp[pos];
    }
    ++maxDepth[root];
    dp[root] = max(maxDepth[root], dp[root]);
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> G(n + 1);
    for (int i = 2; i <= n; ++i) {
        int p;
        cin >> p;
        G[p].push_back(i);
    }
    vector<int> dp(n + 1);
    vector<int> maxDepth(n + 1);
    dfs(1, G, dp, maxDepth);
    cout << dp[1] << '\n';

    return 0;
}