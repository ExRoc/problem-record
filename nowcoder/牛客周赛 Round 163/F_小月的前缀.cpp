#include <bits/stdc++.h>
using namespace std;

const int maxcnt = 500000 + 100;
const int Size = 26;

struct Trie {
    int root, cnt;
    int tree[maxcnt][Size];
    long long val[maxcnt], idx[maxcnt];

    int create() {
        ++cnt;
        memset(tree[cnt], 0, sizeof(tree[cnt]));
        val[cnt] = 0;
        idx[cnt] = 0;
        return cnt;
    }

    void Init() {
        cnt = 0;
        root = create();
    }

    inline int id(const char& ch) { return ch - 'a'; }

    void add(const string& s, int v, int i) {
        int pos = root;
        for (int i = 0; i < (int)s.length(); ++i) {
            int w = id(s[i]);
            if (tree[pos][w] == 0) {
                tree[pos][w] = create();
            }
            pos = tree[pos][w];
        }
        val[pos] = v;
        idx[pos] = i;
    }

    void query(const string& s) {
        int pos = root;
        int ansPos = -1;
        for (int i = 0; i < (int)s.length(); ++i) {
            int w = id(s[i]);
            if (tree[pos][w] == 0) {
                break;
            }
            pos = tree[pos][w];
            if (val[pos] > 0) {
                ansPos = pos;
            }
        }
        if (ansPos == -1) {
            cout << 0 << '\n';
            return;
        }
        --val[ansPos];
        cout << idx[ansPos] << '\n';
    }
} trie;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    trie.Init();
    for (int i = 1; i <= n; ++i) {
        string s;
        int c;
        cin >> s >> c;
        trie.add(s, c, i);
    }
    while (q--) {
        string t;
        cin >> t;
        trie.query(t);
    }

    return 0;
}