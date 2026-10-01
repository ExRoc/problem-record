#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    map<string, int> cnt;
    int ansCnt = 0;
    for (int i = 0; i < n; ++i) {
        int c;
        cin >> c;
        for (int j = 0; j < c; ++j) {
            string s;
            cin >> s;
            ++cnt[s];
            if (cnt[s] == n) {
                ++ansCnt;
            }
        }
    }
    cout << ansCnt << '\n';
    for (const auto& [key, value] : cnt) {
        if (value == n) {
            cout << key << '\n';
        }
    }

    return 0;
}