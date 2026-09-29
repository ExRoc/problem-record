#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long MOD = 998244353;
    int n;
    cin >> n;
    map<int, int> cnt;
    for (int i = 1; i <= n; ++i) {
        int p;
        cin >> p;
        ++cnt[p];
    }
    vector<int> cnt01(2, 0);
    vector<int> p(n);
    p[0] = 0;
    --cnt[0];
    ++cnt01[0];
    long long ans = 2;
    for (int i = 1; i < n; ++i) {
        int cnt01LessIdx = 0;
        if (cnt01[0] == cnt01[1]) {
            ans = ans * 2 % MOD;
        }
        if (cnt01[0] > cnt01[1]) {
            cnt01LessIdx = 1;
        }
        if (cnt[cnt01[cnt01LessIdx]] != 0) {
            p[i] = cnt01[cnt01LessIdx];
            ++cnt01[cnt01LessIdx ^ 1];
            --cnt[cnt01[cnt01LessIdx]];
        } else {
            cnt01LessIdx ^= 1;
            p[i] = cnt01[cnt01LessIdx];
            ++cnt01[cnt01LessIdx ^ 1];
            --cnt[cnt01[cnt01LessIdx]];
        }
    }
    cout << ans << '\n';

    return 0;
}
