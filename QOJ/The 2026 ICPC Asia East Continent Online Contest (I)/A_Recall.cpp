#include <bits/stdc++.h>
using namespace std;

struct Op {
    int idx;
    char op;
    int x;

    Op() {}

    Op(int idx, char op, int x) : idx(idx), op(op), x(x) {}

    bool operator<(const Op& other) const { return idx < other.idx; }
};

void Clear(stack<int>& sta, map<int, vector<Op>>& opIdx, int i, set<int>& st,
           string& ans) {
    while (!sta.empty()) {
        int topX = sta.top();
        int idxTmp =
            upper_bound(opIdx[topX].begin(), opIdx[topX].end(), Op(i, 0, 0)) -
            opIdx[topX].begin();
        if (idxTmp == (int)opIdx[topX].size()) {
            st.erase(topX);
            sta.pop();
            ans += '-';
        } else {
            Op opTmp = opIdx[topX][idxTmp];
            if (opTmp.op == 'F' || opTmp.op == '+') {
                st.erase(topX);
                sta.pop();
                ans += '-';
            } else {
                break;
            }
        }
    }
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
        cin >> n;
        vector<Op> ops(n + 1);
        map<int, vector<Op>> opIdx;
        for (int i = 1; i <= n; ++i) {
            ops[i].idx = i;
            cin >> ops[i].op >> ops[i].x;
            opIdx[ops[i].x].push_back(ops[i]);
        }
        for (auto& [key, value] : opIdx) {
            sort(value.begin(), value.end());
        }
        set<int> st;
        stack<int> sta;
        string ans;
        for (int i = 1; i <= n; ++i) {
            int op = ops[i].op;
            int x = ops[i].x;
            if (op == '+') {
                while (st.find(x) != st.end()) {
                    st.erase(sta.top());
                    sta.pop();
                    ans += '-';
                }
                Clear(sta, opIdx, i, st, ans);
                ans += '+';
                st.insert(x);
                sta.push(x);
            } else if (op == 'F') {
                while (st.find(x) != st.end()) {
                    st.erase(sta.top());
                    sta.pop();
                    ans += '-';
                }
                Clear(sta, opIdx, i, st, ans);
                ans += '?';
            } else {
                ans += '?';
            }
        }
        cout << ans << '\n';
    }

    return 0;
}
