#include <bits/stdc++.h>
using namespace std;

long long getSum(vector<long long>& sum, int l, int r, long long MOD) {
    if (l == 0) {
        return sum[r] % MOD;
    }
    return ((sum[r] - sum[l - 1]) % MOD + MOD) % MOD;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long MOD = 998244353;
    long long M, N, X, K;
    cin >> M >> N >> X >> K;
    vector<int> f(M);
    for (int i = 0; i < M; ++i) {
        cin >> f[i];
    }
    long long beginX = -1;
    long long beginStep = -1;
    long long T = -1;
    vector<long long> sum(M);
    vector<int> step(M, -1);
    for (int i = 0; i < N; ++i) {
        step[X] = i;
        ++sum[X];
        X = f[X];
        if (step[X] != -1) {
            beginX = X;
            beginStep = step[X];
            T = i + 1 - step[X];
            break;
        }
    }
    if (T != -1) {
        X = beginX;
        for (int i = 0; i < T; ++i) {
            sum[X] = (sum[X] * ((N - beginStep) / T)) % MOD;
            X = f[X];
        }
        X = beginX;
        long long NN = (N - beginStep) % T;
        for (int i = 0; i < NN; ++i) {
            ++sum[X];
            X = f[X];
        }
    }
    sum[0] %= MOD;
    for (int i = 1; i < M; ++i) {
        sum[i] %= MOD;
        sum[i] += sum[i - 1];
        sum[i] %= MOD;
    }
    long long ans = 0;
    for (int i = 0; i < M; ++i) {
        long long tmp = 0;
        if (i + K - 1 < M) {
            tmp = getSum(sum, i, i + K - 1, MOD);
        } else {
            tmp = getSum(sum, i, M - 1, MOD);
            tmp += getSum(sum, 0, (i + K - 1) % M, MOD);
            tmp %= MOD;
        }
        ans += tmp * (((N - tmp) % MOD + MOD) % MOD) % MOD;
        ans %= MOD;
    }
    cout << ans << '\n';

    return 0;
}