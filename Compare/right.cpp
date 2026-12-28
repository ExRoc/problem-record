#include <bits/stdc++.h>
using namespace std;

int cal(const vector<int>& nums, int n) {
    vector<int> idx(n + 1, -1);
    int k = 0;
    for (int i = 0; i < n * 2; ++i) {
        if (idx[nums[i]] == -1) {
            idx[nums[i]] = i;
        } else {
            k += i - idx[nums[i]];
        }
    }
    return k;
}

void solve(int n, int k) {
    vector<int> nums(n << 1);
    for (int i = 0; i < n; ++i) {
        nums[i] = nums[i + n] = i + 1;
    }
    sort(nums.begin(), nums.end());
    do {
        if (cal(nums, n) == k) {
            for (int num : nums) {
                cout << num << ' ';
            }
            cout << '\n';
            return;
        }
    } while (next_permutation(nums.begin(), nums.end()));
    cout << -1 << '\n';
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
        int n;
        long long k;
        cin >> n >> k;
        solve(n, k);
    }

    return 0;
}