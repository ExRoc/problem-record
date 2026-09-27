#include <bits/stdc++.h>
using namespace std;

void init(vector<int>& fa, int n) {
    for (int i = 1; i <= n; ++i) {
        fa[i] = i;
    }
}

int find(vector<int>& fa, int x) {
    return fa[x] == x ? x : fa[x] = find(fa, fa[x]);
}

void unit(vector<int>& fa, int x, int y) {
    x = find(fa, x);
    y = find(fa, y);
    fa[x] = y;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, t;
    cin >> n >> k >> t;
    vector<int> p(n + 1), faL(n + 1), faR(n + 1);
    init(faL, n);
    init(faR, n);
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
        unit(faL, max(p[i], i), min(p[i], i));
        unit(faR, min(p[i], i), max(p[i], i));
    }
    set<int> st;
    vector<int> w(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int fL = find(faL, i);
        if (st.find(fL) != st.end()) {
            continue;
        }
        st.insert(fL);
        ++w[fL];
        --w[find(faR, i)];
    }
    map<int, int> wcnt;
    wcnt[0] = 1;
    for (int i = 1; i <= n; ++i) {
        w[i] += w[i - 1];
        ++wcnt[w[i]];
    }
    int r = 0;
    int s = 0;
    long long ans = 0;
    for (int l = 1; l <= n; ++l) {
        while ((r < l) || (r < n && s < t)) {
            --wcnt[w[r]];
            ++r;
            if (find(faR, r) == r && find(faL, r) >= l) {
                ++s;
            }
        }
        if (s >= t) {
            ans += wcnt[k - w[l - 1]];
        }
        if (find(faL, l) == l && find(faR, l) <= r) {
            --s;
        }
    }
    cout << ans << '\n';

    return 0;
}