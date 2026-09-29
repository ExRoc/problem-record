#include <bits/stdc++.h>
using namespace std;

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
        cin >> n;
        unordered_map<int, int> cnt;
        cnt.reserve(n * 1.3);
        for (int i = 0; i < n; ++i) {
            int a;
            cin >> a;
            ++cnt[a];
        }
        int base = 0;
        vector<int> tmp;
        for (int i = 0; i <= n; ++i) {
            if (cnt[i] != 0) {
                tmp.push_back(i);
                --cnt[i];
            } else {
                base = i;
                break;
            }
        }
        for (int x : tmp) {
            ++cnt[x];
        }
        for (int i = 0; i < base; ++i) {
            --cnt[i];
        }
        map<int, int> ansMap;
        int q;
        cin >> q;
        int ans = 0;
        while (q--) {
            int k;
            cin >> k;
            if (ansMap.find(k) != ansMap.end()) {
                ans ^= ansMap[k];
                continue;
            }
            vector<int> tmp;
            for (int i = base; i <= n; ++i) {
                if (cnt[i] != 0) {
                    tmp.push_back(i);
                    --cnt[i];
                } else if (cnt[k - i] != 0) {
                    tmp.push_back(k - i);
                    --cnt[k - i];
                } else {
                    ans ^= i;
                    ansMap[k] = i;
                    break;
                }
            }
            for (int x : tmp) {
                ++cnt[x];
            }
        }
        cout << ans << '\n';
    }

    return 0;
}