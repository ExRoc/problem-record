#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    int maxn = max(m * 2, n);
    const int INF = 0x3f3f3f3f;
    vector<int> dis(maxn + 1, INF);
    dis[n] = 0;
    queue<int> que;
    que.push(n);
    while (!que.empty()) {
        int tmp = que.front();
        que.pop();
        if (tmp * 2 <= maxn && dis[tmp * 2] > dis[tmp] + 1) {
            dis[tmp * 2] = dis[tmp] + 1;
            que.push(tmp * 2);
        }
        if (tmp - 1 > 0 && dis[tmp - 1] > dis[tmp] + 1) {
            dis[tmp - 1] = dis[tmp] + 1;
            que.push(tmp - 1);
        }
    }
    cout << dis[m] << '\n';

    return 0;
}