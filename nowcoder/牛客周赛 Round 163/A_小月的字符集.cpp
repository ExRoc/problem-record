#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    char ca, cb;
    cin >> ca >> cb;
    for (char ch : s) {
        if (ch != ca && ch != cb) {
            cout << ch << '\n';
            return 0;
        }
    }

    return 0;
}