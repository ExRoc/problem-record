#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;

    Point() {}

    Point(long long x, long long y) : x(x), y(y) {}

    bool operator<(const Point& other) const { return false; }
};

Point operator-(const Point& p1, const Point& p2) {
    return Point(p1.x - p2.x, p1.y - p2.y);
}

long long operator^(const Point& p1, const Point& p2) {
    return p1.x * p2.y - p1.y * p2.x;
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
        long long w, h, x1, y1, x2, y2;
        cin >> w >> h >> x1 >> y1 >> x2 >> y2;
        Point p1(x1, y1), p2(x2, y2);
        cout << max({
                    abs((Point(0, 0) - p1) ^ (p2 - p1)),
                    abs((Point(w, 0) - p1) ^ (p2 - p1)),
                    abs((Point(0, h) - p1) ^ (p2 - p1)),
                    abs((Point(w, h) - p1) ^ (p2 - p1)),
                })
             << '\n';
    }

    return 0;
}