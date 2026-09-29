#include <bits/stdc++.h>
using namespace std;

const int maxcnt = 500000 + 100;
const int Size = 26;

struct Trie {
    int root, cnt;
    int tree[maxcnt][Size];
    int val[maxcnt];

    int create() {
        ++cnt;
        memset(tree[cnt], 0, sizeof(tree[cnt]));
        val[cnt] = 0;
        return cnt;
    }

    void Init() {
        cnt = 0;
        root = create();
    }

    inline int id(const char& ch) { return ch - 'a'; }

    void add(const string& s, vector<long long>& lcp, long long& ans) {
        int pos = root;
        int len = s.length();
        for (int i = 0; i < len; ++i) {
            int w = id(s[i]);
            if (tree[pos][w] == 0) {
                tree[pos][w] = create();
            }
            pos = tree[pos][w];
            ++val[pos];
            if (i + 1 > lcp[val[pos]]) {
                ans -= lcp[val[pos]] ^ val[pos];
                lcp[val[pos]] = (i + 1);
                ans += lcp[val[pos]] ^ val[pos];
            }
        }
    }
} trie;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    trie.Init();
    int n;
    cin >> n;
    long long ans = 0;
    vector<long long> lcp(n + 1);
    for (int i = 1; i <= n; ++i) {
        string s;
        cin >> s;
        ans += i;
        trie.add(s, lcp, ans);
        cout << ans << '\n';
    }

    return 0;
}
