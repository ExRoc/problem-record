#include <bits/stdc++.h>
using namespace std;

int getId(char ch1, char ch2) { return (((ch1 - '0') << 1) | (ch2 - '0')); }

int getId(char ch1, char ch2, char ch3) {
    return (((ch1 - '0') << 2) | ((ch2 - '0') << 1) | (ch3 - '0'));
}

int getId(const vector<int>& p, int idx, int len) {
    int ret = 0;
    for (int i = 0; i < len; ++i) {
        ret = ((ret << 1) | p[idx + i]);
    }
    return ret;
}

void send(map<int, vector<string>>& mp) {
    int n;
    string P;
    cin >> n >> P;
    vector<int> p(n);
    for (int i = 0; i < n; ++i) {
        p[i] = P[i] - '0';
    }
    vector<int> nextNot2Number(n + 1);
    int beginIdx = n - 2;
    if (n % 2 == 1) {
        beginIdx = n - 3;
        nextNot2Number[n - 1] = (p[n - 1] == 1 ? -1 : 0);
    } else {
        nextNot2Number[n] = 0;
    }
    for (int i = beginIdx; i >= 0; i -= 2) {
        int id = getId(p, i, 2);
        if (id != 2) {
            nextNot2Number[i] = id;
        } else {
            nextNot2Number[i] = nextNot2Number[i + 2];
        }
    }
    string Q;
    for (int i = 0; i + 1 < n; i += 2) {
        int id = getId(p, i, 2);
        if (id == 2) {
            int nextId = nextNot2Number[i];
            if (nextId == 3 || nextId == -1) {
                Q.append("100");
            } else {
                Q.append(mp[id][0]);
            }
        } else {
            if (Q.empty()) {
                Q.append(mp[id][0]);
            } else {
                int qlen = Q.length();
                for (string& s : mp[id]) {
                    if (Q[qlen - 1] == Q[qlen - 2] && Q[qlen - 1] == s[0]) {
                        continue;
                    }
                    if (Q[qlen - 1] == s[0] && s[0] == s[1]) {
                        continue;
                    }
                    Q.append(s);
                    break;
                }
            }
        }
    }
    if (n % 2 == 1) {
        Q += P.back();
    }
    cout << Q.length() << '\n' << Q << endl;
}

void receive(map<int, string>& rmp) {
    int m;
    string Q;
    cin >> m >> Q;
    vector<int> q(m);
    for (int i = 0; i < m; ++i) {
        q[i] = Q[i] - '0';
    }
    string P;
    for (int i = 0; i + 2 < m; i += 3) {
        int id = getId(q, i, 3);
        P.append(rmp[id]);
    }
    if (m % 3 == 1) {
        P += Q.back();
    }
    cout << P.length() << '\n' << P << endl;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    map<int, vector<string>> mp;
    mp[0] = {"001", "110"};
    mp[1] = {"010"};
    mp[2] = {"011", "100"};
    mp[3] = {"101"};
    map<int, string> rmp;
    rmp[1] = rmp[6] = "00";
    rmp[2] = "01";
    rmp[3] = rmp[4] = "10";
    rmp[5] = "11";
    int T, r;
    cin >> T >> r;
    while (T--) {
        if (r == 1) {
            send(mp);
        } else {
            receive(rmp);
        }
    }

    return 0;
}