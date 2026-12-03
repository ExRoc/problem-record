#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int INF = 0x3f3f3f3f;
    int T;
    cin >> T;
    while (T--) {
        int n, s, t;
        cin >> n >> s >> t;
        vector<int> w(n + 1, INF);
        vector<bool> vis(n + 1);
        cin >> w[s] >> w[t];
        vis[s] = vis[t] = true;
        for (int i = 0; i < n - 2; ++i) {
            int nextS = -1;
            for (int j = 1; j <= n; ++j) {
                if (!vis[j]) {
                    cout << "? " << s << ' ' << j << endl;
                    int wTmp;
                    cin >> wTmp;
                    if (wTmp != 0) {
                        w[j] = min(w[j], wTmp - w[s]);
                    }
                    if (nextS == -1) {
                        nextS = j;
                    } else {
                        if (w[nextS] > w[j]) {
                            nextS = j;
                        }
                    }
                }
            }
            vis[nextS] = true;
            s = nextS;
        }
        cout << '!';
        for (int i = 1; i <= n; ++i) {
            cout << ' ' << w[i];
        }
        cout << endl;
    }

    return 0;
}