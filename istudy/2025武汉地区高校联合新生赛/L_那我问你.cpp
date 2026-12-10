#include <bits/stdc++.h>
using namespace std;

int main() {
#ifdef ExRoc
    freopen("test.txt", "r", stdin);
#endif  // ExRoc
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, c;
    cin >> a >> b >> c;
    printf(
        "The paper you submitted have %d Pros and %d Cons, so I have %d "
        "Questions for you.",
        a, b, c);

    return 0;
}