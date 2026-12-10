#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, len;
    cin >> N >> len;
    if (N >= 21 || (1 << (N - 1)) >= len) {
        for (int i = 0; i < len; ++i) {
            cout << '1';
        }
        cout << '\n';
        return 0;
    }
    for (int i = 0; i < (1 << (N - 1)); ++i) {
        cout << 1;
    }
    for (int i = (1 << (N - 1)); i < len; ++i) {
        cout << ((i - (1 << (N - 1))) & 1);
    }
    cout << '\n';

    return 0;
}