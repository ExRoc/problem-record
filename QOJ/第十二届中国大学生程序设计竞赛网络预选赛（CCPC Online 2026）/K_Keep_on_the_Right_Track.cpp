#include <bits/stdc++.h>
using namespace std;

template <int MOD>
class ModInt {
   public:
    constexpr ModInt(long long v = 0) : val_(v % MOD) {
        if (val_ < 0) {
            val_ += MOD;
        }
    }

    constexpr int value() const { return val_; }

    static constexpr int mod() { return MOD; }

    constexpr ModInt pow(long long n) const {
        ModInt res = 1;
        ModInt a = *this;
        if (n < 0) {
            a = a.inv();
            n = -n;
        }
        while (n) {
            if (n & 1) {
                res *= a;
            }
            a *= a;
            n >>= 1;
        }
        return res;
    }

    constexpr ModInt inv() const { return pow(MOD - 2); }

    constexpr ModInt operator-() const { return ModInt(-val_); }

    constexpr ModInt& operator+=(const ModInt& rhs) {
        val_ += rhs.val_;
        if (val_ >= MOD) {
            val_ -= MOD;
        }
        return *this;
    }

    constexpr ModInt& operator-=(const ModInt& rhs) {
        val_ -= rhs.val_;
        if (val_ < 0) {
            val_ += MOD;
        }
        return *this;
    }

    constexpr ModInt& operator*=(const ModInt& rhs) {
        val_ = static_cast<long long>(val_) * rhs.val_ % MOD;
        return *this;
    }

    constexpr ModInt& operator/=(const ModInt& rhs) {
        return *this *= rhs.inv();
    }

    constexpr ModInt& operator++() { return *this += 1; }

    constexpr ModInt operator++(int) {
        ModInt old = *this;
        ++(*this);
        return old;
    }

    constexpr ModInt& operator--() { return *this -= 1; }

    constexpr ModInt operator--(int) {
        ModInt old = *this;
        --(*this);
        return old;
    }

    friend constexpr ModInt operator+(ModInt a, const ModInt& b) {
        return a += b;
    }

    friend constexpr ModInt operator-(ModInt a, const ModInt& b) {
        return a -= b;
    }

    friend constexpr ModInt operator*(ModInt a, const ModInt& b) {
        return a *= b;
    }

    friend constexpr ModInt operator/(ModInt a, const ModInt& b) {
        return a /= b;
    }

    friend constexpr bool operator==(const ModInt& a, const ModInt& b) {
        return a.val_ == b.val_;
    }

    friend constexpr bool operator!=(const ModInt& a, const ModInt& b) {
        return a.val_ != b.val_;
    }

    friend constexpr ModInt operator+(long long x, const ModInt& m) {
        return ModInt(x) + m;
    }

    friend constexpr ModInt operator-(long long x, const ModInt& m) {
        return ModInt(x) - m;
    }

    friend constexpr ModInt operator*(long long x, const ModInt& m) {
        return ModInt(x) * m;
    }

    friend constexpr ModInt operator/(long long x, const ModInt& m) {
        return ModInt(x) / m;
    }

    friend std::ostream& operator<<(std::ostream& os, const ModInt& m) {
        return os << m.val_;
    }

    friend std::istream& operator>>(std::istream& is, ModInt& m) {
        long long x;
        is >> x;
        m = ModInt(x);
        return is;
    }

   private:
    int val_;
};

typedef ModInt<998244353> modint;

struct Edge {
    int pos;
    long long w;

    Edge() {}

    Edge(int pos, long long w) : pos(pos), w(w) {}

    bool operator<(const Edge& other) const { return false; }
};

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, t;
    cin >> n >> m >> t;
    string s;
    cin >> s;
    s = ' ' + s;
    vector<vector<Edge>> G(n + 1);
    vector<int> degin(n + 1, 0);
    vector<int> originDegin(n + 1, 0);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        G[v].push_back(Edge(u, w));
        ++degin[u];
        ++originDegin[u];
    }
    const long long INF = 0x3f3f3f3f3f3f3f3f;
    vector<long long> dis(n + 1, INF);
    dis[t] = 0;
    vector<modint> dp(n + 1);
    dp[t] = 0;
    queue<int> que;
    que.push(t);
    vector<modint> minDisCnt(n + 1);
    minDisCnt[t] = 1;
    while (!que.empty()) {
        int posTmp = que.front();
        que.pop();
        for (const Edge& edge : G[posTmp]) {
            int pos = edge.pos;
            long long w = edge.w;
            if (dis[pos] > dis[posTmp] + w) {
                minDisCnt[pos] = minDisCnt[posTmp];
            } else if (dis[pos] == dis[posTmp] + w) {
                minDisCnt[pos] += minDisCnt[posTmp];
            }
            if (s[pos] == '0') {
                dp[pos] += dp[posTmp] + w;
                dis[pos] = min(dis[pos], dis[posTmp] + w);
            } else {
                if (dis[pos] > dis[posTmp] + w) {
                    dis[pos] = dis[posTmp] + w;
                    dp[pos] = (w + dp[posTmp]) * minDisCnt[posTmp];
                } else if (dis[pos] == dis[posTmp] + w) {
                    dis[pos] = dis[posTmp] + w;
                    dp[pos] += (w + dp[posTmp]) * minDisCnt[posTmp];
                }
            }
            --degin[pos];
            if (degin[pos] == 0) {
                que.push(pos);
                if (s[pos] == '1') {
                    dp[pos] *= modint(1) / minDisCnt[pos];
                } else {
                    dp[pos] *= modint(1) / originDegin[pos];
                }
            }
        }
    }
    for (int i = 1; i <= n; ++i) {
        cout << dp[i] << ' ';
    }
    cout << '\n';

    return 0;
}