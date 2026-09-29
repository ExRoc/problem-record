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
        int n, P;
        cin >> n >> P;
        vector<pair<string, int>> strs = {
            {"WrongProblem", 100},
            {"SameProblem", 30},
            {"UnreasonableLimitForProblem", 5},
            {"WeakTestsForProblem", 3},
            {"BadProblem", 1},
            {"UnreasonableProblemArrangement", 10}};
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            string S;
            cin >> S;
            for (int j = 0; j < 5; ++j) {
                if (S.substr(0, S.length() - 1) == strs[j].first) {
                    if (S.back() >= 'A' && S.back() <= 'L') {
                        ans += strs[j].second;
                    }
                }
            }
            if (S == strs.back().first) {
                ans += strs.back().second;
            }
        }
        if (ans > P) {
            cout << "Joker" << '\n';
        } else {
            cout << "Judger" << '\n';
        }
    }

    return 0;
}