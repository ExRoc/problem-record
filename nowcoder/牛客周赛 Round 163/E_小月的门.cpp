#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;

    Point() {}

    Point(long long x, long long y) : x(x), y(y) {}

    Point(const Point& p) : x(p.x), y(p.y) {}

    bool operator<(const Point& other) const {
        return x == other.x ? y < other.y : x < other.x;
    }
};

long long operator^(const Point& a, const Point& b) {
    return a.x * b.y - a.y * b.x;
}

long long operator*(const Point& a, const Point& b) {
    return a.x * b.x + a.y * b.y;
}

Point operator-(const Point& a, const Point& b) {
    return Point(a.x - b.x, a.y - b.y);
}

long long sign(long long x) {
    if (x == 0) {
        return 0;
    }
    return x > 0 ? 1 : -1;
}

struct Line {
    Point s, e;

    Line() {}

    Line(const Point& s, const Point& e) : s(s), e(e) {}

    bool operator<(const Line& other) const { return false; }
};

bool inter(const Line& l1, const Line& l2) {
    return max(l1.s.x, l1.e.x) >= min(l2.s.x, l2.e.x) &&
           max(l2.s.x, l2.e.x) >= min(l1.s.x, l1.e.x) &&
           max(l1.s.y, l1.e.y) >= min(l2.s.y, l2.e.y) &&
           max(l2.s.y, l2.e.y) >= min(l1.s.y, l1.e.y) &&
           sign((l2.s - l1.e) ^ (l1.s - l1.e)) *
                   sign((l2.e - l1.e) ^ (l1.s - l1.e)) <
               0 &&
           sign((l1.s - l2.e) ^ (l2.s - l2.e)) *
                   sign((l1.e - l2.e) ^ (l2.s - l2.e)) <
               0;
}

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    Line g;
    cin >> g.s.x >> g.s.y >> g.e.x >> g.e.y;
    int ans = 0;
    for (int i = 0; i < n; ++i) {
        Line l;
        cin >> l.s.x >> l.s.y >> l.e.x >> l.e.y;
        if (inter(l, g)) {
            if (((g.e - g.s) ^ (l.s - g.s)) > 0 &&
                ((g.e - g.s) ^ (l.e - g.s)) < 0) {
                --ans;
            } else if (((g.e - g.s) ^ (l.s - g.s)) < 0 &&
                       ((g.e - g.s) ^ (l.e - g.s)) > 0) {
                ++ans;
            }
            // cout << "i = " << i << " inter ans = " << ans << '\n';
        }
    }
    cout << ans << '\n';

    return 0;
}