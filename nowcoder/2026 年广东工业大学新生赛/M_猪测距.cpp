#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> d(n + 1);
        int ans = 1;
        for (int i = 2; i <= n; ++i) {
            cout << "? 1 " << i << endl;
            cin >> d[i];
            if (d[i] >= d[ans]) {
                ans = i;
            }
        }
        cout << "! " << ans << endl;
    }

    return 0;
}