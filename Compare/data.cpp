#include <bits/stdc++.h>
using namespace std;

long long random_in_range(long long l, long long r) {
    static mt19937_64 engine(
        random_device{}() ^
        chrono::steady_clock::now().time_since_epoch().count());
    std::uniform_int_distribution<long long> dist(l, r);
    return dist(engine);
}

int main() {
    ios::sync_with_stdio(false);

    int n = random_in_range(2, 10);
    int m = random_in_range(1, max(n * 2, 2000));
    cout << n << ' ' << m << '\n';
    vector<string> roles{"ZP", "FP"};
    string cards = "PKDFNWJZ";
    for (int i = 0; i < n; ++i) {
        if (i == 0) {
            cout << "MP ";
        } else {
            cout << roles[random_in_range(0, 1)] << " ";
        }
        for (int i = 0; i < 4; ++i) {
            cout << cards[random_in_range(0, cards.size() - 1)] << " ";
        }
        cout << '\n';
    }
    for (int i = 1; i < m; ++i) {
        cout << cards[random_in_range(0, cards.size() - 1)] << " ";
    }
    cout << "F" << '\n';

    return 0;
}