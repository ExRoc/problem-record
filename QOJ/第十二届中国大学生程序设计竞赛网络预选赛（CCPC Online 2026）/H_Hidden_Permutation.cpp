#include <bits/stdc++.h>
using namespace std;

void solveFirst(int n) {
    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        cin >> p[i];
    }
    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cout << p[(i + j) % n] << ' ';
        }
        cout << '\n';
    }
    int first = p[0];
    reverse(p.begin(), p.end());
    int firstIdx = 0;
    for (int i = 0; i < n; ++i) {
        if (p[i] == first) {
            firstIdx = i;
            break;
        }
    }
    for (int i = 0; i < n; ++i) {
        cout << p[(firstIdx + i) % n] << ' ';
    }
    cout << '\n';
}

void output(const vector<vector<int>>& p, int n, int row, int first) {
    int firstIdx = -1;
    for (int i = 0; i < n; ++i) {
        if (p[row][i] == first) {
            firstIdx = i;
        }
    }
    for (int i = 0; i < n; ++i) {
        cout << p[row][(firstIdx + i) % n] << ' ';
    }
    cout << '\n';
}

void solveSecond(int n) {
    vector<vector<int>> p(n, vector<int>(n));
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            cin >> p[i][j];
        }
    }
    int flag = 0;
    for (int i = 0; i < n; ++i) {
        if (p[0][i] == 1) {
            flag = p[0][(i + 1) % n];
        }
    }
    int rIdx = -1;
    int cnt = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (p[i][j] == 1) {
                if (p[i][(j + 1) % n] == flag) {
                    ++cnt;
                } else {
                    rIdx = i;
                }
            }
        }
    }
    if (cnt == 1) {
        int first = p[0][0];
        output(p, n, 1, first);
        return;
    }
    int first = p[rIdx][0];
    output(p, n, 0, first);
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string firstOrSecond;
    int n;
    cin >> firstOrSecond >> n;
    if (firstOrSecond == "first") {
        solveFirst(n);
    } else {
        solveSecond(n);
    }

    return 0;
}