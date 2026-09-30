#include <bits/stdc++.h>
using namespace std;

int find(vector<int>& fa, int x) {
    return fa[x] == x ? x : fa[x] = find(fa, fa[x]);
}

void unit(vector<int>& fa, vector<int>& v, int x, int y) {
    x = find(fa, x);
    y = find(fa, y);
    if (x != y) {
        fa[x] = y;
        v[y] ^= v[x];
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, M;
    cin >> N >> M;
    vector<int> v(N + 2, 0);
    for (int i = 1; i <= N; ++i) {
        cin >> v[i];
    }
    vector<int> fa(N + 2);
    for (int i = N + 1; i >= 1; --i) {
        v[i] ^= v[i - 1];
        fa[i] = i;
    }
    for (int i = 0; i < M; ++i) {
        int L, R;
        cin >> L >> R;
        unit(fa, v, L, R + 1);
    }
    bool allZero = true;
    for (int i = 1; i <= N + 1; ++i) {
        if (v[find(fa, i)] != 0) {
            allZero = false;
            break;
        }
    }
    if (allZero) {
        cout << "YES" << '\n';
    } else {
        cout << "NO" << '\n';
    }

    return 0;
}