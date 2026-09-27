#include <bits/stdc++.h>
using namespace std;

int calZero(int x) {
    int ret = 0;
    while ((x & 1) == 0) {
        ++ret;
        x >>= 1;
    }
    return ret;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string x;
    int k;
    cin >> x >> k;
    if (x == "0") {
        cout << "YES" << '\n';
        return 0;
    }
    map<char, int> mp;
    for (int i = 1; i < 10; ++i) {
        mp[i + '0'] = calZero(i);
    }
    for (int i = 10; i < 16; ++i) {
        mp[i - 10 + 'A'] = calZero(i);
        mp[i - 10 + 'a'] = calZero(i);
    }
    for (int i = x.length() - 1; i >= 0; --i) {
        if (x[i] == '0') {
            k -= 4;
        } else {
            k -= mp[x[i]];
            break;
        }
    }
    if (k <= 0) {
        cout << "YES" << '\n';
    } else {
        cout << "NO" << '\n';
    }

    return 0;
}