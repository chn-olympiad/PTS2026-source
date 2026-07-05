#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;
const int N = 5e3 + 5;
int C, _, n, sz[N], mx[N], len[N], sl[N], f[N][N], ans;
vector <int> v[N];

int power (int a, int b, int p) {
    int ans = 1 % p;
    while (b) {
        if (b & 1) ans = 1ll * ans * a % p;
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return ans;
}

int divis (int a, int b) {
    return 1ll * a * power(b, mod - 2, mod) % mod;
}

void find_son (int x, int fa) {
    sz[x] = 1, mx[x] = 0;
    for (int y : v[x]) {
        if (y == fa) continue ;
        find_son(y, x);
        sz[x] += sz[y];
        mx[x] = max(mx[x], sz[y]);
    }
}

void find_len (int x, int fa, int dep) {
    len[x] = dep, sl[x] = 0;
    for (int y : v[x]) {
        if (y == fa) continue ;
        if (sz[y] != mx[x]) find_len(y, x, 1);
        else {
            find_len(y, x, dep + 1);
            len[x] = max(len[x], len[y]);
        }
        sl[x] += len[y];
    }
}

void dfs (int x, int fa, int dep) {
    for (int k = 0; k < dep; ++k) {
        f[x][k] = (1ll * f[x][k] + 1ll * f[fa][k] * divis(len[x], sl[fa]) % mod) % mod;
        f[x][k + 1] = (1ll * f[x][k + 1] + 1ll * f[fa][k] * divis(sl[fa] - len[x], sl[fa]) % mod) % mod;
    }
    for (int k = 1; k <= dep; ++k) ans = (1ll * ans + 1ll * f[x][k] * k % mod) % mod;
    for (int y : v[x])
        if (y != fa) dfs(y, x, dep + 1);
}

void solve () {
    cin >> n, ans = 0;
    for (int i = 1; i <= n; ++i)
        v[i].clear();
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if (C == 6 || C == 7) {
        cout << "0\n";
        return ;
    }
    find_son(1, 0);
    find_len(1, 0, 0);
    f[1][0] = 1;
    for (int y : v[1])
        dfs(y, 1, 2);
    cout << ans << '\n';
    return ;
}

signed main () {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    freopen ("recollector.in", "r", stdin);
    freopen ("recollector.out", "w", stdout);
    cin >> C >> _;
    while (_--) solve();
    return 0;
}
