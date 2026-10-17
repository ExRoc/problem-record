#include <bits/stdc++.h>
using namespace std;

bool cmp(long long a, long long b) { return a > b; }

bool judge(const vector<long long>& a, long long n, long long m, int k) {
    vector<long long> aTmp;
    long long sumATmp = 0;
    for (int i = 0; i < k; ++i) {
        if (a[i] / n <= 1) {
            continue;
        }
        aTmp.push_back(a[i] / n);
        sumATmp += aTmp.back();
    }
    if (sumATmp < m) {
        return false;
    }
    sort(aTmp.begin(), aTmp.end(), cmp);
    long long mTmp = m;
    for (long long aaTmp : aTmp) {
        if (mTmp >= aaTmp) {
            mTmp -= aaTmp;
        } else {
            break;
        }
    }
    if (mTmp != 1) {
        return true;
    }
    return aTmp.front() >= 3;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long n, m;
        cin >> n >> m;
        int k;
        cin >> k;
        vector<long long> a(k);
        for (int i = 0; i < k; ++i) {
            cin >> a[i];
        }
        if (judge(a, n, m, k) || judge(a, m, n, k)) {
            cout << "Yes" << '\n';
        } else {
            cout << "No" << '\n';
        }
    }

    return 0;
}