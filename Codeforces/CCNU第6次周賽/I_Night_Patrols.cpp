#include <bits/stdc++.h>
using namespace std;

struct Interval {
    long long l, r;

    Interval() {}

    Interval(long long l, long long r) : l(l), r(r) {}

    bool operator<(const Interval& other) const {
        return l == other.l ? r > other.r : l < other.l;
    }
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long C, B;
    int n;
    cin >> C >> n >> B;
    if (n == 0) {
        cout << 0 << '\n';
        return 0;
    }
    vector<Interval> intervals(n);
    for (int i = 0; i < n; ++i) {
        cin >> intervals[i].l >> intervals[i].r;
        --intervals[i].r;
    }
    sort(intervals.begin(), intervals.end());
    vector<Interval> newIntervals;
    newIntervals.push_back(intervals[0]);
    vector<long long> gaps;
    for (int i = 1; i < n; ++i) {
        if (intervals[i].l <= newIntervals.back().r + 1) {
            newIntervals.back().r = max(newIntervals.back().r, intervals[i].r);
        } else {
            gaps.push_back(intervals[i].l - newIntervals.back().r - 1);
            newIntervals.push_back(intervals[i]);
        }
    }
    sort(gaps.begin(), gaps.end());
    int ans = newIntervals.size();
    for (long long gap : gaps) {
        if (B >= gap) {
            B -= gap;
            --ans;
        }
    }
    cout << ans << '\n';

    return 0;
}