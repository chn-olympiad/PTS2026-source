#include <bits/stdc++.h>
#define int long long
#define For(i, x, y) for (int i = (x); i <= (y); i++)
#define rep(i, x, y) for (int i = (x); i >= (y); i--)
#define pb emplace_back
#define sz(v) (int)((v).size())
using namespace std;
using vi = vector<int>;
int _, T;
int n, m;
vi a, b;
void solve1() {
    int v = 0;
    for (int x : a) v ^= x;
    if (v == b[0]) {
        cout << "Yes\n";
        For (i, 1, n - m) cout << "1 ";
        cout << '\n';
        return;
    }
    cout << "No\n";
    return;
}
bool ok;
void dfs(vi c, vi res) {
    if (ok) return;
    if (sz(c) == m) {
        if (b == c) {
            cout << "Yes\n";
            for (int x : res) cout << x << ' ';
            cout << '\n';
            ok = 1;
        }
        return;
    }
    int v = c[0] ^ c[1];
    vi d;
    For (i, 2, (int)(c.size()) - 1) d.pb(c[i]);
    d.pb(v);
    res.pb(1);
    dfs(d, res);
    res.pop_back();
    res.pb(2);
    d.clear();
    int len = (int)(c.size());
    d.pb(c[len - 2] ^ c[len - 1]);
    For (i, 0, len - 3) d.pb(c[i]);
    dfs(d, res);
    return;
}
void Main() {
    cin >> n >> m;
    a.clear(); b.clear();
    For (i, 1, n) {
        int x; cin >> x;
        a.pb(x);
    }
    For (i, 1, m) {
        int x; cin >> x;
        b.pb(x);
    }
    if (m == 1) {
        solve1();
        return;
    }
    if (n <= 16 && m <= 16) {
        ok = 0;
        dfs(a, vi{});
        if (!ok) {
            cout << "No\n";
            return;
        }
        return;
    }
    cout << "No\n";
    return;
}
signed main() {
    freopen("night.in", "r", stdin);
    freopen("night.out", "w", stdout);
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    cin >> _ >> T;
    while (T--) Main();
    return 0;
}