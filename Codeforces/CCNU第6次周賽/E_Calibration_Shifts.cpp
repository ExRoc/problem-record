#include <bits/stdc++.h>
using namespace std;

struct Node {
    int l, r;
    long long w;

    Node() {}

    Node(int l, int r, long long w) : l(l), r(r), w(w) {}

    bool intervalWith(const Node& other) {
        return l <= other.r && r >= other.l;
    }

    bool operator<(const Node& other) const { return false; }
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Node> nodes(n + 1);
    vector<long long> sum(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> nodes[i].l >> nodes[i].r >> nodes[i].w;
        sum[i] = sum[i - 1] + nodes[i].w;
    }
    vector<int> noIntervalL(n + 1), noIntervalR(n + 1);
    for (int i = 1; i <= n; ++i) {
        noIntervalL[i] = noIntervalR[i] = i;
        for (int j = i - 1; j >= 1; --j) {
            if (!nodes[i].intervalWith(nodes[j])) {
                noIntervalL[i] = j;
            } else {
                break;
            }
        }
        for (int j = i + 1; j <= n; ++j) {
            if (!nodes[i].intervalWith(nodes[j])) {
                noIntervalR[i] = j;
            } else {
                break;
            }
        }
    }
    const long long INF = 0x3f3f3f3f3f3f3f3f;
    vector<vector<long long>> dp(n + 1, vector<long long>(n + 1, INF));
    for (int len = 1; len <= n; ++len) {
        for (int l = 1; l + len - 1 <= n; ++l) {
            int r = l + len - 1;
            for (int mid = l; mid <= r; ++mid) {
                if (noIntervalL[mid] > l || noIntervalR[mid] < r) {
                    continue;
                }
                long long tmp = sum[r] - sum[l - 1];
                if (mid - 1 >= l) {
                    tmp += dp[l][mid - 1];
                }
                if (mid + 1 <= r) {
                    tmp += dp[mid + 1][r];
                }
                dp[l][r] = min(dp[l][r], tmp);
            }
        }
    }
    if (dp[1][n] == INF) {
        cout << "IMPOSSIBLE" << '\n';
        return 0;
    }
    cout << dp[1][n] << '\n';

    return 0;
}