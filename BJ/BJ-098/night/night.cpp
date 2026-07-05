#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;
const int N = 5e3 + 5;
int C, _, n, m, a[N], b[N], xo[N];

void solve () {
    cin >> n >> m;
    for (int i = 1; i <= n; ++i) cin >> a[i];
    for (int i = 1; i <= m; ++i) cin >> b[i];
    if (C == 3) {
        int ans = 0;
        for (int i = 1; i <= n; ++i) ans ^= a[i];
        if (ans == b[1]) {
            cout << "Yes\n";
            for (int i = 1; i < n; ++i) cout << "1 ";
            cout << '\n';
        } else cout << "No\n";
    } else if (4 <= C && C <= 6) {
        bool flag = 0;
        int pl = 0, pr = 0;
        for (int i = 1; i <= n; ++i) xo[i] = xo[i - 1] ^ a[i];
        for (int l = 1; l <= n; ++l) {
            for (int r = l; r <= n; ++r) {
                if ((xo[r] ^ xo[l - 1]) == b[1] || (xo[r] ^ xo[l - 1]) == b[2]) flag = 1, pl = l, pr = r;
            }
        }
        if (!flag) cout << "No\n";
        else {
            cout << "Yes\n";
            cout << pl << ' ' << pr << '\n';
        }
    }
    return ;
}

signed main () {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen ("night.in", "r", stdin);
    freopen ("night.out", "w", stdout);
    cin >> C >> _;
    while (_--) solve();
    return 0;
}
