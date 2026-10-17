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
    int ansA = 1, ansB = n;
    int d = n - 1;
    for (int a = 1; a <= n; ++a) {
        if (n % a == 0) {
            int b = n / a;
            if (b >= a && b - a < d) {
                d = b - a;
                ansA = a;
                ansB = b;
            }
        }
    }
    cout << ansA << ' ' << ansB << '\n';

    return 0;
}