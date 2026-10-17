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
    vector<string> strs(n);
    for (int i = 0; i < n; ++i) {
        cin >> strs[i];
    }
    bool flag = false;
    for (int i = 0; i < n; ++i) {
        if (strs[i][0] == strs[i][1] && strs[i][0] == 'O') {
            strs[i][0] = strs[i][1] = '+';
            flag = true;
            break;
        }
        if (strs[i][3] == strs[i][4] && strs[i][3] == 'O') {
            strs[i][3] = strs[i][4] = '+';
            flag = true;
            break;
        }
    }
    if (!flag) {
        cout << "NO" << '\n';
        return 0;
    }
    cout << "YES" << '\n';
    for (int i = 0; i < n; ++i) {
        cout << strs[i] << '\n';
    }

    return 0;
}