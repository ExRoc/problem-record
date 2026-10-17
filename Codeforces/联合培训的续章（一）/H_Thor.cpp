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
    vector<set<int>> messages(n + 1);
    vector<int> apps({0});
    int id = 1;
    int lastT = 0;
    int ans = 0;
    for (int i = 1; i <= q; ++i) {
        int type;
        cin >> type;
        if (type == 1) {
            int x;
            cin >> x;
            messages[x].insert(id++);
            ++ans;
            apps.push_back(x);
        } else if (type == 2) {
            int x;
            cin >> x;
            ans -= messages[x].size();
            messages[x].clear();
        } else if (type == 3) {
            int t;
            cin >> t;
            for (int j = lastT + 1; j <= t; ++j) {
                int x = apps[j];
                if (messages[x].empty()) {
                    continue;
                }
                if (messages[x].find(j) == messages[x].end()) {
                    continue;
                }
                messages[x].erase(j);
                --ans;
            }
            lastT = max(lastT, t);
        }
        cout << ans << '\n';
    }

    return 0;
}