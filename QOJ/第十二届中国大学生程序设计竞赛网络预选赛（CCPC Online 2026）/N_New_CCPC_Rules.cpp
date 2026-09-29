#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m, hh, mm;
        scanf("%d %d %d:%d", &n, &m, &hh, &mm);
        mm += 60 * hh;
        if (mm >= 240) {
            cout << "YES" << '\n';
            continue;
        }
        if (m >= 50) {
            cout << "YES" << '\n';
            continue;
        }
        if (m * 10 >= 2 * n) {
            cout << "YES" << '\n';
            continue;
        }
        cout << "NO" << '\n';
    }

    return 0;
}