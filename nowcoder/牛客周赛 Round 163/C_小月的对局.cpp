#include <bits/stdc++.h>
using namespace std;

int lowbit(int x) { return x & -x; }

bool dfs(int statusA, int statusB, int n, const vector<int>& a,
         const vector<int>& b, map<int, map<int, bool>> dp) {
    map<int, map<int, bool>>::iterator it = dp.find(statusA);
    if (it != dp.end()) {
        map<int, bool>::iterator itt = (it->second).find(statusB);
        if (itt != (it->second).end()) {
            return itt->second;
        }
    }
    if (statusA == 0) {
        return dp[statusA][statusB] = false;
    }
    for (int i = 0; i < n; ++i) {
        if (((statusA >> i) & 1) != 0) {
            a[i];
            bool bAllLose = true;
            for (int j = 0; j < n; ++j) {
                if (((statusB >> j) & 1) != 0) {
                    if (__gcd(a[i], b[j]) == 1) {
                        bool res = dfs(statusA ^ (1 << i), statusB ^ (1 << j),
                                       n, a, b, dp);
                        if (!res) {
                            bAllLose = false;
                            break;
                        }
                    }
                }
            }
            if (bAllLose) {
                return dp[statusA][statusB] = true;
            }
        }
    }
    return dp[statusA][statusB] = false;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }
    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        cin >> b[i];
    }
    map<int, map<int, bool>> dp;
    if (dfs((1 << n) - 1, (1 << n) - 1, n, a, b, dp)) {
        cout << "Alice" << '\n';
    } else {
        cout << "Bob" << '\n';
    }

    return 0;
}