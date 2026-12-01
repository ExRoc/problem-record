#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long W;
    int h, w;
    cin >> W >> h >> w;
    map<long long, int> dCnt;
    int mustChangeCnt = 0;
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            long long A;
            cin >> A;
            long long row = (A - 1) / W;
            long long rowL = row * W + 1;
            long long rowR = row * W + W;
            long long AL = A - j;
            long long AR = A + (w - 1 - j);
            if (AL < rowL || AR > rowR) {
                ++mustChangeCnt;
            } else {
                ++dCnt[A - (i * W + j + 1)];
            }
        }
    }
    long long ans = h * w;
    for (const auto& [key, value] : dCnt) {
        ans = min(ans, 1LL * h * w - value);
    }
    cout << ans << '\n';

    return 0;
}