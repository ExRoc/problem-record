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
    if (n == 1) {
        cout << 1 << '\n';
        return 0;
    }
    vector<vector<long long>> a(n, vector<long long>(n));
    int zeroRow, zeroCol;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> a[i][j];
            if (a[i][j] == 0) {
                zeroRow = i;
                zeroCol = j;
            }
        }
    }
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        if (i != zeroRow) {
            for (int j = 0; j < n; ++j) {
                sum += a[i][j];
            }
            break;
        }
    }
    long long sumTmp = sum;
    for (int j = 0; j < n; ++j) {
        if (j != zeroCol) {
            sumTmp -= a[zeroRow][j];
        }
    }
    if (sumTmp < 1 || sumTmp > 1000000000000000000LL) {
        cout << -1 << '\n';
        return 0;
    }
    a[zeroRow][zeroCol] = sumTmp;
    for (int i = 0; i < n; ++i) {
        sumTmp = 0;
        for (int j = 0; j < n; ++j) {
            sumTmp += a[i][j];
        }
        if (sumTmp != sum) {
            cout << -1 << '\n';
            return 0;
        }
    }
    for (int j = 0; j < n; ++j) {
        sumTmp = 0;
        for (int i = 0; i < n; ++i) {
            sumTmp += a[i][j];
        }
        if (sumTmp != sum) {
            cout << -1 << '\n';
            return 0;
        }
    }
    sumTmp = 0;
    for (int i = 0; i < n; ++i) {
        sumTmp += a[i][i];
    }
    if (sumTmp != sum) {
        cout << -1 << '\n';
        return 0;
    }
    sumTmp = 0;
    for (int i = 0; i < n; ++i) {
        sumTmp += a[i][n - i - 1];
    }
    if (sumTmp != sum) {
        cout << -1 << '\n';
        return 0;
    }
    cout << a[zeroRow][zeroCol] << '\n';

    return 0;
}