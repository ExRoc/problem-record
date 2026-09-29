#include <bits/stdc++.h>
using namespace std;

bool judge(vector<long long>& ans, int n, const vector<long long>& a,
           long long k) {
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (ans[i] > a[j]) {
                ++cnt;
            }
        }
    }
    return cnt >= 19;
}

bool dfs(int depth, const vector<long long>& a, int n, long long k,
         vector<long long>& ans) {
    if (depth == n) {
        ans[0] += k;
        if (judge(ans, n, a, k)) {
            return true;
        }
        ans[0] -= k;
        return false;
    }
    for (int i = 0; i < n; ++i) {
        if (k >= 1) {
            ans[depth] = 1;
            if (dfs(depth + 1, a, n, k - 1, ans)) {
                return true;
            }
        }
        if (k >= a[i]) {
            ans[depth] = a[i];
            if (dfs(depth + 1, a, n, k - a[i], ans)) {
                return true;
            }
        }
        if (k >= a[i] + 1) {
            ans[depth] = a[i] + 1;
            if (dfs(depth + 1, a, n, k - a[i] - 1, ans)) {
                return true;
            }
        }
    }
    return false;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 6;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    long long k;
    cin >> k;
    vector<long long> ans(n);
    if (dfs(0, a, n, k, ans)) {
        cout << "YES" << '\n';
        for (long long x : ans) {
            cout << x << ' ';
        }
        cout << '\n';
    } else {
        cout << "NO" << '\n';
    }

    return 0;
}