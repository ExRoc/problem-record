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

using ModInt998244353 = ModInt<998244353>;
using ModInt1000000007 = ModInt<1000000007>;

class String {
   public:
    // 时间复杂度 O(n + upperBound)
    static vector<int> SuffixArray(const vector<int>& s, int upperBound) {
        assert(0 <= upperBound);
        for (int val : s) {
            assert(0 <= val && val <= upperBound);
        }
        return SaIs(s, upperBound);
    }

    // 时间复杂度 O(n log n)
    template <class T>
    static vector<int> SuffixArray(const vector<T>& s) {
        int n = (int)s.size();
        vector<int> indices(n);
        iota(indices.begin(), indices.end(), 0);
        sort(indices.begin(), indices.end(),
             [&](int left, int right) { return s[left] < s[right]; });
        vector<int> mappedArray(n);
        int currentRank = 0;
        for (int i = 0; i < n; i++) {
            if (i && s[indices[i - 1]] != s[indices[i]]) {
                currentRank++;
            }
            mappedArray[indices[i]] = currentRank;
        }
        return SaIs(mappedArray, currentRank);
    }

    // 时间复杂度 O(n)
    static vector<int> SuffixArray(const string& s) {
        int n = (int)s.size();
        vector<int> mappedArray(n);
        for (int i = 0; i < n; i++) {
            mappedArray[i] = s[i];
        }
        return SaIs(mappedArray, 255);
    }

    // 时间复杂度 O(n)
    template <class T>
    static vector<int> LcpArray(const vector<T>& s,
                                const vector<int>& suffixArray) {
        assert(s.size() == suffixArray.size());
        int n = (int)s.size();
        assert(n >= 1);
        vector<int> rank(n);
        for (int i = 0; i < n; i++) {
            assert(0 <= suffixArray[i] && suffixArray[i] < n);
            rank[suffixArray[i]] = i;
        }
        vector<int> lcpArray(n - 1);
        int matchLength = 0;
        for (int i = 0; i < n; i++) {
            if (matchLength > 0) {
                matchLength--;
            }
            if (rank[i] == 0) {
                continue;
            }
            int prevPos = suffixArray[rank[i] - 1];
            while (prevPos + matchLength < n && i + matchLength < n &&
                   s[prevPos + matchLength] == s[i + matchLength]) {
                matchLength++;
            }
            lcpArray[rank[i] - 1] = matchLength;
        }
        return lcpArray;
    }

    // 时间复杂度 O(n)
    static vector<int> LcpArray(const string& s,
                                const vector<int>& suffixArray) {
        int n = (int)s.size();
        vector<int> mappedArray(n);
        for (int i = 0; i < n; i++) {
            mappedArray[i] = s[i];
        }
        return LcpArray(mappedArray, suffixArray);
    }

    // 时间复杂度 O(n)
    template <class T>
    static vector<int> ZAlgorithm(const vector<T>& s) {
        int n = (int)s.size();
        if (n == 0) {
            return {};
        }
        vector<int> zArray(n);
        zArray[0] = 0;
        for (int i = 1, left = 0; i < n; i++) {
            int& matchLength = zArray[i];
            if (left + zArray[left] <= i) {
                matchLength = 0;
            } else {
                matchLength = min(left + zArray[left] - i, zArray[i - left]);
            }
            while (i + matchLength < n &&
                   s[matchLength] == s[i + matchLength]) {
                matchLength++;
            }
            if (left + zArray[left] < i + zArray[i]) {
                left = i;
            }
        }
        zArray[0] = n;
        return zArray;
    }

    // 时间复杂度 O(n)
    static vector<int> ZAlgorithm(const string& s) {
        int n = (int)s.size();
        vector<int> mappedArray(n);
        for (int i = 0; i < n; i++) {
            mappedArray[i] = s[i];
        }
        return ZAlgorithm(mappedArray);
    }

   private:
    static vector<int> SaNaive(const vector<int>& s) {
        int n = (int)s.size();
        vector<int> suffixArray(n);
        iota(suffixArray.begin(), suffixArray.end(), 0);
        sort(suffixArray.begin(), suffixArray.end(), [&](int left, int right) {
            if (left == right) {
                return false;
            }
            while (left < n && right < n) {
                if (s[left] != s[right]) {
                    return s[left] < s[right];
                }
                left++;
                right++;
            }
            return left == n;
        });
        return suffixArray;
    }

    static vector<int> SaDoubling(const vector<int>& s) {
        int n = (int)s.size();
        vector<int> suffixArray(n), rank = s, tmpRank(n);
        iota(suffixArray.begin(), suffixArray.end(), 0);
        for (int step = 1; step < n; step *= 2) {
            auto cmp = [&](int left, int right) {
                if (rank[left] != rank[right]) {
                    return rank[left] < rank[right];
                }
                int rankNextLeft = left + step < n ? rank[left + step] : -1;
                int rankNextRight = right + step < n ? rank[right + step] : -1;
                return rankNextLeft < rankNextRight;
            };
            sort(suffixArray.begin(), suffixArray.end(), cmp);
            tmpRank[suffixArray[0]] = 0;
            for (int i = 1; i < n; i++) {
                int currentRank = tmpRank[suffixArray[i - 1]];
                bool isDifferent = cmp(suffixArray[i - 1], suffixArray[i]);
                tmpRank[suffixArray[i]] = currentRank + (isDifferent ? 1 : 0);
            }
            swap(tmpRank, rank);
        }
        return suffixArray;
    }

    template <int THRESHOLD_NAIVE = 10, int THRESHOLD_DOUBLING = 40>
    static vector<int> SaIs(const vector<int>& s, int upperBound) {
        int n = (int)s.size();
        if (n == 0) {
            return {};
        }
        if (n == 1) {
            return {0};
        }
        if (n == 2) {
            if (s[0] < s[1]) {
                return {0, 1};
            } else {
                return {1, 0};
            }
        }
        if (n < THRESHOLD_NAIVE) {
            return SaNaive(s);
        }
        if (n < THRESHOLD_DOUBLING) {
            return SaDoubling(s);
        }

        vector<int> suffixArray(n);
        vector<bool> isSType(n);
        for (int i = n - 2; i >= 0; i--) {
            isSType[i] =
                (s[i] == s[i + 1]) ? isSType[i + 1] : (s[i] < s[i + 1]);
        }
        vector<int> sumL(upperBound + 1), sumS(upperBound + 1);
        for (int i = 0; i < n; i++) {
            if (!isSType[i]) {
                sumS[s[i]]++;
            } else {
                sumL[s[i] + 1]++;
            }
        }
        for (int i = 0; i <= upperBound; i++) {
            sumS[i] += sumL[i];
            if (i < upperBound) {
                sumL[i + 1] += sumS[i];
            }
        }

        auto induce = [&](const vector<int>& lmsPos) {
            fill(suffixArray.begin(), suffixArray.end(), -1);
            vector<int> bucket(upperBound + 1);
            copy(sumS.begin(), sumS.end(), bucket.begin());
            for (auto pos : lmsPos) {
                if (pos == n) {
                    continue;
                }
                suffixArray[bucket[s[pos]]++] = pos;
            }
            copy(sumL.begin(), sumL.end(), bucket.begin());
            suffixArray[bucket[s[n - 1]]++] = n - 1;
            for (int i = 0; i < n; i++) {
                int curPos = suffixArray[i];
                if (curPos >= 1 && !isSType[curPos - 1]) {
                    suffixArray[bucket[s[curPos - 1]]++] = curPos - 1;
                }
            }
            copy(sumL.begin(), sumL.end(), bucket.begin());
            for (int i = n - 1; i >= 0; i--) {
                int curPos = suffixArray[i];
                if (curPos >= 1 && isSType[curPos - 1]) {
                    suffixArray[--bucket[s[curPos - 1] + 1]] = curPos - 1;
                }
            }
        };

        vector<int> lmsIndex(n + 1, -1);
        int numLms = 0;
        for (int i = 1; i < n; i++) {
            if (!isSType[i - 1] && isSType[i]) {
                lmsIndex[i] = numLms++;
            }
        }
        vector<int> lmsPos;
        lmsPos.reserve(numLms);
        for (int i = 1; i < n; i++) {
            if (!isSType[i - 1] && isSType[i]) {
                lmsPos.push_back(i);
            }
        }

        induce(lmsPos);

        if (numLms) {
            vector<int> sortedLms;
            sortedLms.reserve(numLms);
            for (int pos : suffixArray) {
                if (lmsIndex[pos] != -1) {
                    sortedLms.push_back(pos);
                }
            }
            vector<int> recArr(numLms);
            int recUpper = 0;
            recArr[lmsIndex[sortedLms[0]]] = 0;
            for (int i = 1; i < numLms; i++) {
                int left = sortedLms[i - 1], right = sortedLms[i];
                int endLeft = (lmsIndex[left] + 1 < numLms)
                                  ? lmsPos[lmsIndex[left] + 1]
                                  : n;
                int endRight = (lmsIndex[right] + 1 < numLms)
                                   ? lmsPos[lmsIndex[right] + 1]
                                   : n;
                bool isSame = true;
                if (endLeft - left != endRight - right) {
                    isSame = false;
                } else {
                    while (left < endLeft) {
                        if (s[left] != s[right]) {
                            break;
                        }
                        left++;
                        right++;
                    }
                    if (left == n || s[left] != s[right]) {
                        isSame = false;
                    }
                }
                if (!isSame) {
                    recUpper++;
                }
                recArr[lmsIndex[sortedLms[i]]] = recUpper;
            }

            auto recSa =
                SaIs<THRESHOLD_NAIVE, THRESHOLD_DOUBLING>(recArr, recUpper);

            for (int i = 0; i < numLms; i++) {
                sortedLms[i] = lmsPos[recSa[i]];
            }
            induce(sortedLms);
        }
        return suffixArray;
    }
};

string moveK(string s, int n, int k) {
    int l = 0;
    int r = n - 1;
    while (l < r && k > 0) {
        if (s[l] == '0') {
            ++l;
            continue;
        }
        if (s[r] == '1') {
            --r;
            continue;
        }
        swap(s[l], s[r]);
        --k;
        ++l;
        --r;
    }
    return s;
}

string reverseAndMoveK(string s, int n, int k) {
    reverse(s.begin(), s.end());
    int tot = 0;
    for (char ch : s) {
        if (ch == '1') {
            ++tot;
        }
    }
    int cnt1 = 0;
    int r = 0;
    int minLen = n;
    vector<int> ls;
    for (int l = 0; l < n; ++l) {
        while (r < n && cnt1 < tot - k) {
            if (s[r] == '1') {
                ++cnt1;
            }
            ++r;
        }
        if (cnt1 == tot - k) {
            if (r - l < minLen) {
                ls.clear();
                ls.push_back(l);
                minLen = r - l;
            } else if (r - l == minLen) {
                ls.push_back(l);
            }
        }
        if (s[l] == '1') {
            --cnt1;
        }
    }
    vector<int> suffixArray = String::SuffixArray(s);
    vector<int> rank(n);
    for (int i = 0; i < n; ++i) {
        rank[suffixArray[i]] = i;
    }
    int minRankL = ls[0];
    for (int l : ls) {
        if (rank[l] < rank[minRankL]) {
            minRankL = l;
        }
    }
    string ans;
    for (int i = 0; i < minLen; ++i) {
        ans += s[minRankL + minLen - i - 1];
    }
    for (int i = 0; i < n; ++i) {
        if (i < (int)ans.length()) {
            if (ans[i] == '1') {
                continue;
            }
            if (k > 0) {
                ans[i] = '1';
                --k;
            }
        } else {
            if (k > 0) {
                ans += '1';
                --k;
            } else {
                ans += '0';
            }
        }
    }
    reverse(ans.begin(), ans.end());
    return ans;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    string ans1 = moveK(s, n, k);
    string ans2 = reverseAndMoveK(s, n, k - 1);
    string ansS = min(ans1, ans2);
    ModInt1000000007 ans = 0;
    for (char ch : ansS) {
        ans = ans * 2 + ch - '0';
    }
    cout << ans << '\n';

    return 0;
}