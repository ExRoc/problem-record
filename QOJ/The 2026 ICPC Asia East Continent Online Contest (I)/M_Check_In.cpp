#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    map<string, int> status;
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        status[s] = 0;
    }
    for (int i = 0; i < m; ++i) {
        string s;
        cin >> s;
        if (status.find(s) == status.end()) {
            cout << "WRONG" << '\n';
        } else {
            if (status[s] == 0) {
                cout << "OK" << '\n';
                status[s] = 1;
            } else {
                cout << "REPEAT" << '\n';
            }
        }
    }

    return 0;
}
