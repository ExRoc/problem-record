#include <bits/stdc++.h>
using namespace std;

int sign(int x) {
    if (x >= 0) {
        return 1;
    }
    return -1;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> t(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        cin >> t[i];
        if (t[i] < 0) {
            --k;
        }
    }
    if (k < 0) {
        cout << -1 << '\n';
        return 0;
    }
    int firstNegIdx = n + 1;
    int lastNegIdx = n + 1;
    for (int i = 1; i <= n; ++i) {
        if (t[i] < 0) {
            if (firstNegIdx == n + 1) {
                firstNegIdx = i;
            }
            lastNegIdx = i;
        }
    }
    if (firstNegIdx == n + 1) {
        cout << 0 << '\n';
        return 0;
    }
    int ans = 1;
    if (lastNegIdx != n) {
        ++ans;
    }
    vector<int> gaps;
    int lastPosIdx;
    for (int i = firstNegIdx + 1; i <= lastNegIdx; ++i) {
        if (sign(t[i]) != sign(t[i - 1])) {
            ++ans;
            if (t[i] >= 0) {
                gaps.push_back(0);
                lastPosIdx = i;
            } else {
                gaps.back() = i - lastPosIdx;
            }
        }
    }
    sort(gaps.begin(), gaps.end());
    for (int gap : gaps) {
        if (k >= gap) {
            k -= gap;
            ans -= 2;
        }
    }
    if (lastNegIdx != n && k >= n - lastNegIdx) {
        --ans;
    }
    cout << ans << '\n';

    return 0;
}