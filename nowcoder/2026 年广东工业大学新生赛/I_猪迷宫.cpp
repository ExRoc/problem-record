#include <bits/stdc++.h>
using namespace std;

struct Status {
    int x, y, dir;

    Status() {}

    Status(int x, int y, int dir) : x(x), y(y), dir(dir) {}

    bool operator<(const Status& other) const { return false; }
};

int id(int x, int y, int n, int m) { return x * m + y; }

bool in(int x, int y, int n, int m) {
    return x >= 0 && x < n && y >= 0 && y < m;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const vector<vector<int>> dir{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<char> strs(n * m);
        for (int i = 0; i < n; ++i) {
            string str;
            cin >> str;
            for (int j = 0; j < m; ++j) {
                strs[id(i, j, n, m)] = str[j];
            }
        }
        vector<vector<bool>> vis(4, vector<bool>(n * m));
        int x, y;
        cin >> x >> y;
        --x;
        --y;
        queue<Status> que;
        for (int i = 0; i < 4; ++i) {
            vis[i][id(x, y, n, m)] = true;
            que.push(Status(x, y, i));
        }
        while (!que.empty()) {
            Status status = que.front();
            que.pop();
            int x = status.x + dir[status.dir][0];
            int y = status.y + dir[status.dir][1];
            if (!in(x, y, n, m) || strs[id(x, y, n, m)] == '1') {
                for (int i = 0; i < 4; ++i) {
                    x = status.x + dir[i][0];
                    y = status.y + dir[i][1];
                    if (in(x, y, n, m) && strs[id(x, y, n, m)] == '0' &&
                        !vis[i][id(x, y, n, m)]) {
                        vis[i][id(x, y, n, m)] = true;
                        que.push(Status(x, y, i));
                    }
                }
            } else {
                if (!vis[status.dir][id(x, y, n, m)]) {
                    vis[status.dir][id(x, y, n, m)] = true;
                    que.push(Status(x, y, status.dir));
                }
            }
        }
        int ans = 0;
        for (int i = 0; i < n * m; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (vis[j][i]) {
                    ++ans;
                    break;
                }
            }
        }
        cout << ans << '\n';
    }

    return 0;
}