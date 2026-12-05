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
        string s;
        cin >> s;
        int idx0 = -1;
        for (int i = 0; i < (int)s.length(); ++i) {
            if (s[i] == '0') {
                idx0 = i;
                break;
            }
        }
        if (idx0 == -1) {
            cout << "1 " << s.length() << " 1 1" << '\n';
            continue;
        }
        int len = s.length() - idx0;
        string maxS = s;
        int l, r;
        for (int i = 0; i + len - 1 < (int)s.length(); ++i) {
            if (s[i] == '0') {
                continue;
            }
            string sTmp = s;
            for (int j = 0; j < len; ++j) {
                sTmp[idx0 + j] = ((s[idx0 + j] - '0') ^ (s[i + j] - '0')) + '0';
            }
            if (maxS < sTmp) {
                maxS = sTmp;
                l = i + 1;
                r = i + len;
            }
        }
        cout << "1 " << s.length() << ' ' << l << ' ' << r << '\n';
    }

    return 0;
}