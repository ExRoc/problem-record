#include <bits/stdc++.h>
using namespace std;

int count(const vector<vector<int>>& a, int H, int W) {
    int ret = 0;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (i + 1 < H && a[i][j] == a[i + 1][j]) {
                ++ret;
            }
            if (j + 1 < W && a[i][j] == a[i][j + 1]) {
                ++ret;
            }
        }
    }
    return ret;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H, W;
    cin >> H >> W;
    vector<vector<int>> a(H, vector<int>(W));
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            cin >> a[i][j];
        }
    }
    int ans = count(a, H, W);
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            int x = a[i][j];
            for (int k = 1; k <= 3; ++k) {
                a[i][j] = k;
                ans = max(ans, count(a, H, W));
            }
            a[i][j] = x;
        }
    }
    cout << ans << '\n';

    return 0;
}