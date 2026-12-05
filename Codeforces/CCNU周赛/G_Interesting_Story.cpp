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
        vector<vector<int>> d(5);
        for (int i = 0; i < n; ++i) {
            string s;
            cin >> s;
            vector<int> cnt(5);
            for (char ch : s) {
                ++cnt[ch - 'a'];
            }
            for (int j = 0; j < 5; ++j) {
                d[j].push_back(cnt[j] * 2 - s.length());
            }
        }
        int ans = 0;
        for (int i = 0; i < 5; ++i) {
            sort(d[i].begin(), d[i].end(), [](int x, int y) { return x > y; });
            int sum = 0;
            int ansTmp = 0;
            for (int j = 0; j < n; ++j) {
                if (sum + d[i][j] > 0) {
                    sum += d[i][j];
                    ++ansTmp;
                } else {
                    break;
                }
            }
            ans = max(ans, ansTmp);
        }
        cout << ans << '\n';
    }

    return 0;
}