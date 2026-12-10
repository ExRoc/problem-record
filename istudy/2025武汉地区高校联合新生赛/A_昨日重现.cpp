#include <bits/stdc++.h>
using namespace std;

long long getTimes(const string& s, const string& name) {
    vector<int> dp(name.length() + 1);
    dp[0] = 1;
    for (int i = 0; i < (int)s.length(); ++i) {
        for (int j = (int)name.length(); j >= 1; --j) {
            if (s[i] == name[j - 1]) {
                dp[j] += dp[j - 1];
            }
        }
    }
    return dp[name.length()];
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    vector<string> names = {"HUST", "WHU", "WHUT", "HZAU", "CCNU"};
    sort(names.begin(), names.end());
    string ansName = names.front();
    long long ansTimes = 0;
    for (const string& name : names) {
        long long times = getTimes(s, name);
        if (times > ansTimes) {
            ansTimes = times;
            ansName = name;
        } else if (times == ansTimes) {
            ansName = min(ansName, name);
        }
    }
    cout << ansName << ' ' << ansTimes << '\n';

    return 0;
}