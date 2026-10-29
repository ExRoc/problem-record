#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, M;
    cin >> n >> M;
    vector<int> facCnt(M + 1);
    for (int i = 2; i <= M; ++i) {
        for (int j = 0; j <= M; j += i) {
            ++facCnt[j];
        }
    }
    vector<int> a;
    a.push_back(-1);
    for (int i = 1; i <= n; ++i) {
        int aTmp;
        cin >> aTmp;
        a.push_back(aTmp);
        a.push_back(-1);
    }
    long long ans = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
        int l = i - 1;
        int r = i + 1;
        int gcd = 0;
        while (l >= 0 && r < (int)a.size()) {
            if (a[l] == -1) {
                --l;
                ++r;
                continue;
            }
            gcd = __gcd(gcd, abs(a[l] - a[r]));
            ans += facCnt[gcd];
            --l;
            ++r;
        }
    }
    cout << ans << '\n';

    return 0;
}