#include <bits/stdc++.h>
using namespace std;

#define file(name) freopen(#name".in", "r", stdin), freopen(#name".out", "w", stdout)
#define _f(i, a, b) for(int i = a; i <= b; i++)
#define _d(i, a, b) for(int i = a; i >= b; --i)
using ll = long long;
using pii = pair<int, int>;
#define fi first
#define se second
#define all(container) container.begin(), container.end()

constexpr int N = 1e5 + 5;

int n = 1000, p[N];
mt19937 rnd(time(0));
void solve() {
    iota(p + 1, p + n, 1);
    shuffle(p + 1, p + n , rnd);
    cout << 9 << ' ' << 1 << '\n';
    cout << n << '\n';

    // _f(i, 0, n - 1) {
    //     if(p[i] == 0) {
    //         sort(p, p + i + 1), sort(p + i + 1, p + n);
    //         reverse(p, p + i + 1);
    //         break;
    //     }
    // }

    _f(i, 0, n - 1) cout << p[i] << ' ';
    cout << '\n';
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    solve();
    return 0;
}