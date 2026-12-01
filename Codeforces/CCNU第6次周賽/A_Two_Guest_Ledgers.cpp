#include <bits/stdc++.h>
using namespace std;

struct Query {
    int idx, x, y;

    Query() {}

    Query(int idx, int x, int y) : idx(idx), x(x), y(y) {}

    bool operator<(const Query& other) const {
        return y == other.y ? idx < other.idx : y < other.y;
    }
};

void solve(int first, pair<int, int> second, set<Query>& querySet,
           vector<int>& ans, bool equal) {
    if (!equal) {
        return;
    }
    vector<set<Query>::iterator> its;
    for (set<Query>::iterator it = querySet.begin(); it != querySet.end();
         ++it) {
        if (it->y < second.second) {
            its.push_back(it);
            ans[it->idx] = max(second.first - 1 - it->y, 0) + first - it->x;
        } else {
            break;
        }
    }
    for (int i = 0; i < (int)its.size(); ++i) {
        querySet.erase(its[i]);
    }
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> A(n + 1), B(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> A[i];
    }
    for (int i = 1; i <= n; ++i) {
        cin >> B[i];
    }
    set<int> originBSet(B.begin(), B.end());
    vector<Query> querys(q);
    vector<vector<Query>> querysOfX(n + 1);
    vector<int> ans(q, -1);
    for (int i = 0; i < q; ++i) {
        querys[i].idx = i;
        cin >> querys[i].x >> querys[i].y;
        querysOfX[querys[i].x].push_back(querys[i]);
        if (querys[i].x == 0 && querys[i].y == 0) {
            ans[i] = 0;
        }
    }
    set<int> setA, setB;
    pair<int, int> second = make_pair(1, 1);
    set<Query> querySet;
    bool equal = false;
    for (const Query& query : querysOfX[0]) {
        if (query.x == 0 && query.y == 0) {
            continue;
        }
        querySet.insert(query);
    }
    for (int first = 1; first <= n; ++first) {
        for (const Query& query : querysOfX[first]) {
            querySet.insert(query);
        }
        if (setA.find(A[first]) != setA.end()) {
            solve(first, second, querySet, ans, equal);
            continue;
        }
        setA.insert(A[first]);
        while (second.first <= n && setB.find(A[first]) == setB.end()) {
            setB.insert(B[second.first]);
            ++second.first;
        }
        if (setA.size() == setB.size() && setB.find(A[first]) != setB.end()) {
            equal = true;
            second.second = second.first;
            while (second.second <= n &&
                   setB.find(B[second.second]) != setB.end()) {
                ++second.second;
            }
        } else {
            equal = false;
            if (originBSet.find(A[first]) == originBSet.end()) {
                break;
            }
        }
        solve(first, second, querySet, ans, equal);
    }
    for (int i = 0; i < q; ++i) {
        cout << ans[i] << '\n';
    }

    return 0;
}