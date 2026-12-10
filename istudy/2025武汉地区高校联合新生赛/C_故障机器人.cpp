#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    string S;
    cin >> S;
    vector<pair<int, int>> pos(n + 1);
    map<pair<int, int>, vector<int>> mp;
    for (int i = 1; i <= n; ++i) {
        char ch = S[i - 1];
        pos[i] = pos[i - 1];
        if (ch == 'L') {
            --pos[i].first;
        } else if (ch == 'R') {
            ++pos[i].first;
        } else if (ch == 'U') {
            ++pos[i].second;
        } else {
            --pos[i].second;
        }
        mp[pos[i]].push_back(i);
    }
    for (int i = 0; i < q; ++i) {
        int l, r, x, y;
        cin >> l >> r >> x >> y;
        if (x == 0 && y == 0) {
            cout << "YES" << '\n';
            continue;
        }
        map<pair<int, int>, vector<int>>::iterator it =
            mp.find(make_pair(x, y));
        if (it != mp.end() && it->second.front() < l) {
            cout << "YES" << '\n';
            continue;
        }
        x += pos[r].first - pos[l - 1].first;
        y += pos[r].second - pos[l - 1].second;
        it = mp.find(make_pair(x, y));
        if (it != mp.end() && it->second.back() > r) {
            cout << "YES" << '\n';
        } else {
            cout << "NO" << '\n';
        }
    }

    return 0;
}