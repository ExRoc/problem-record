#include <bits/stdc++.h>
using namespace std;

long long solve(const vector<int>& ascIdx, const vector<int>& a, int n, int idx,
                int k, const vector<long long>& ascIdxSum) {
    if (idx > ascIdx.back()) {
        if (a[idx] + k >= a[ascIdx.back()]) {
            return ascIdxSum.back() + a[idx] + k;
        }
        return ascIdxSum.back();
    }
    int idxIdx =
        lower_bound(ascIdx.begin(), ascIdx.end(), idx) - ascIdx.begin();
    if (ascIdx[idxIdx] == idx) {
        int high = ascIdx.size();
        int low = idxIdx;
        while (high - low > 1) {
            int mid = (high + low) >> 1;
            if (a[ascIdx[mid]] >= a[idx] + k) {
                high = mid;
            } else {
                low = mid;
            }
        }
        return ascIdxSum.back() + k - (ascIdxSum[high - 1] - ascIdxSum[idxIdx]);
    }
    if (a[idx] + k < a[ascIdx[idxIdx - 1]]) {
        return ascIdxSum.back();
    }
    int high = ascIdx.size();
    int low = idxIdx - 1;
    while (high - low > 1) {
        int mid = (high + low) >> 1;
        if (a[ascIdx[mid]] >= a[idx] + k) {
            high = mid;
        } else {
            low = mid;
        }
    }
    return ascIdxSum.back() + a[idx] + k -
           (ascIdxSum[high - 1] - ascIdxSum[idxIdx - 1]);
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }
        vector<int> ascIdx;
        vector<long long> ascIdxSum;
        long long ans = 0;
        ascIdx.push_back(0);
        ans += a[0];
        ascIdxSum.push_back(a[0]);
        for (int i = 1; i < n; ++i) {
            if (a[i] < a[ascIdx.back()]) {
                continue;
            }
            ascIdx.push_back(i);
            ans += a[i];
            ascIdxSum.push_back(a[i] + ascIdxSum.back());
        }
        for (int i = 0; i < n; ++i) {
            ans = min(ans, solve(ascIdx, a, n, i, k, ascIdxSum));
        }
        cout << ans << '\n';
    }

    return 0;
}