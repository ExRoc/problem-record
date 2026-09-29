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
        cin >> n;
        vector<vector<int>> p(3, vector<int>(n));
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < n; ++j) {
                cin >> p[i][j];
            }
        }
        vector<set<int>> vote(8);
        vector<int> mask(n + 1);
        for (int i = 1; i <= n; ++i) {
            vote[0].insert(i);
            mask[i] = 0;
        }
        int ans = 0;
        for (int j = 0; j < n; ++j) {
            for (int i = 0; i < 3; ++i) {
                int oldMask = mask[p[i][j]];
                int newMask = (oldMask | (1 << i));
                vote[oldMask].erase(p[i][j]);
                vote[newMask].insert(p[i][j]);
                mask[p[i][j]] = newMask;
            }
            int cnt = 0;
            int allCnt = 0;
            if (!vote[3].empty()) {
                ++cnt;
                allCnt += vote[3].size();
            }
            if (!vote[5].empty()) {
                ++cnt;
                allCnt += vote[5].size();
            }
            if (!vote[6].empty()) {
                ++cnt;
                allCnt += vote[6].size();
            }
            if (!vote[7].empty() &&
                (vote[3].empty() && vote[5].empty() && vote[6].empty())) {
                ++cnt;
            }
            allCnt += vote[7].size();
            if (cnt == 1 && allCnt == j + 1) {
                ++ans;
            }
        }
        cout << ans << '\n';
    }

    return 0;
}