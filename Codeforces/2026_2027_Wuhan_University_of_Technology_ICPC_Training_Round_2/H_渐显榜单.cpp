#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, r;
    cin >> n >> m >> r;
    int f, u, t;
    cin >> f >> u >> t;
    vector<vector<bool>> AC(n + 1, vector<bool>(m));
    for (int i = 0; i < r; ++i) {
        int b, s;
        char p;
        string v;
        cin >> s >> b >> p >> v;
        if (s > t || v == "WA") {
            continue;
        }
        if (t < f) {
            AC[b][p - 'A'] = true;
            continue;
        }
        if (t >= f && t < u) {
            if (s < f) {
                AC[b][p - 'A'] = true;
            }
            continue;
        }
        AC[b][p - 'A'] = true;
    }
    vector<pair<char, int>> ans;
    if (t < f) {
        for (int i = 0; i < m; ++i) {
            int cnt = 0;
            for (int j = 1; j <= n; ++j) {
                if (AC[j][i]) {
                    ++cnt;
                }
            }
            if (cnt >= min(50, n / 5)) {
                ans.push_back(make_pair('A' + i, cnt));
            }
        }
    } else {
        for (int i = 0; i < m; ++i) {
            int cnt = 0;
            for (int j = 1; j <= n; ++j) {
                if (AC[j][i]) {
                    ++cnt;
                }
            }
            ans.push_back(make_pair('A' + i, cnt));
        }
    }
    cout << ans.size() << '\n';
    for (pair<char, int>& p : ans) {
        cout << p.first << ' ' << p.second << '\n';
    }

    return 0;
}