#include <bits/stdc++.h>
using namespace std;

void solveAlice() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<string> A(n);
        for (int i = 0; i < n; ++i) {
            cin >> A[i];
        }
        string xr, xc;
        cin >> xr >> xc;
        for (int i = 0; i < n - 1; ++i) {
            cout << xr[i];
        }
        cout << endl;
    }
}

pair<int, string> getAns(const string& yr, const vector<string>& A, int n) {
    pair<int, string> ans;
    for (int j = 0; j < n; ++j) {
        int tmp = 0;
        for (int i = 0; i < n; ++i) {
            tmp += (yr[i] - '0') ^ (A[i][j] - '0');
        }
        if (tmp >= n - tmp) {
            ans.first += tmp;
            ans.second += '0';
        } else {
            ans.first += n - tmp;
            ans.second += '1';
        }
    }
    return ans;
}

void solveBob() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<string> A(n);
        for (int i = 0; i < n; ++i) {
            cin >> A[i];
        }
        string s;
        cin >> s;
        string yr, yc;
        yr = s;
        yr += '0';
        pair<int, string> ans0 = getAns(yr, A, n);
        yr.back() = '1';
        pair<int, string> ans1 = getAns(yr, A, n);
        if (ans0.first >= ans1.first) {
            yr.back() = '0';
            yc = ans0.second;
        } else {
            yr.back() = '1';
            yc = ans1.second;
        }
        cout << yr << endl << yc << endl;
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string who;
    cin >> who;
    if (who == "Alice") {
        solveAlice();
    } else {
        solveBob();
    }

    return 0;
}