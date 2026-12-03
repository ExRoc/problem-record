#include <bits/stdc++.h>
using namespace std;

class Log2Table {
   public:
    static int Get(int n) {
        static vector<int> table = {0, 0};
        if (n >= static_cast<int>(table.size())) {
            int old = table.size();
            table.resize(n + 1);
            for (int i = max(2, old); i <= n; ++i) {
                table[i] = table[i / 2] + 1;
            }
        }
        return table[n];
    }
};

template <typename S, S (*op)(S, S)>
class SparseTable {
   public:
    explicit SparseTable(const vector<S>& arr) : n_(arr.size()), st_() {
        int k = Log2Table::Get(n_) + 1;
        st_.assign(k, vector<S>(n_));
        for (int i = 0; i < n_; ++i) {
            st_[0][i] = arr[i];
        }
        for (int j = 1; j < k; ++j) {
            int step = 1 << (j - 1);
            for (int i = 0; i + (1 << j) <= n_; ++i) {
                st_[j][i] = op(st_[j - 1][i], st_[j - 1][i + step]);
            }
        }
    }

    S Query(int l, int r) const {
        bool flag = false;
        S s;
        for (int j = Log2Table::Get(n_); j >= 0; --j) {
            if (l + (1 << j) - 1 <= r) {
                if (!flag) {
                    s = st_[j][l];
                    flag = true;
                } else {
                    s = op(s, st_[j][l]);
                }
                l += (1 << j);
            }
        }
        return s;
    }

   private:
    int n_;
    vector<vector<S>> st_;
};

struct Node {
    int pl, pr;
    long long dpSum;

    Node() {}

    Node(int pl, int pr, long long dpSum) : pl(pl), pr(pr), dpSum(dpSum) {}

    bool operator<(const Node& other) const { return false; }
};

ostream& operator<<(ostream& out, const Node& node) {
    return out << node.pl << ' ' << node.pr << ' ' << node.dpSum;
}

Node op(Node node1, Node node2) {
    if (node1.pr >= node2.pl) {
        return Node(node1.pl, node2.pr, node1.dpSum + node2.dpSum);
    }
    return Node(node1.pl, node2.pr,
                node1.dpSum + node2.dpSum + node2.pl - node1.pr);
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
        int n, q;
        cin >> n >> q;
        vector<Node> nodes(n + 1);
        for (int i = 1; i <= n; ++i) {
            int p;
            cin >> p;
            nodes[i].pl = nodes[i].pr = p;
            nodes[i].dpSum = 0;
        }
        SparseTable<Node, op> st(nodes);
        while (q--) {
            int L, R;
            cin >> L >> R;
            cout << st.Query(L, R).dpSum + nodes[L].pl << '\n';
        }
    }

    return 0;
}