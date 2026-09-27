#include <bits/stdc++.h>
using namespace std;

bool isPrime(int x) {
    if (x < 2) {
        return false;
    }
    for (int i = 2; i <= x / i; ++i) {
        if (x % i == 0) {
            return false;
        }
    }
    return true;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    long long ans = 0;
    for (int i = 1; i < (int)s.length(); ++i) {
        int x = (s[i - 1] - '0') * 10 + s[i] - '0';
        if (isPrime(x)) {
            ans += x;
        }
    }
    cout << ans << '\n';

    return 0;
}