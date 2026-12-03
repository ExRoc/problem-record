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
        long long n;
        cin >> n;
        if (n == 1) {
            cout << 1 << '\n';
            continue;
        }
        cout << n * n * n - (n - 2) * (n - 2) * (n - 2) << '\n';
    }

    return 0;
}