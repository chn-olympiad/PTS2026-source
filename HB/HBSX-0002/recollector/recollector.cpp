#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define pb push_back
#define sz(x) (int)x.size()
using namespace std;

LL read() {
    LL s = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') f = (ch == '-' ? -1 : 1), ch = getchar();
    while (ch >= '0' && ch <= '9') s = (s << 1) + (s << 3) + (ch ^ 48), ch = getchar();
    return s * f;
}

template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}
template<typename T> void chkmn(T &x, T y) {x = y < x ? y : x;}

const int mod = 998244353;

int qpow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = 1ll * res * a % mod;
        a = 1ll * a * a % mod, b >>= 1;
    }
    return res;
}

auto fplus = [](int x, int y) {return x + y < mod ? x + y : x + y - mod;};
auto fminus = [](int x, int y) {return x >= y ? x - y : x + mod - y;};
auto Fplus = [](int &x, int y) {x = fplus(x, y);};
auto Fminus = [](int &x, int y) {x = fminus(x, y);};

const int MAXN = 5005;

int n, inv[MAXN], sz[MAXN];
vector<int> e[MAXN];
int f[MAXN][MAXN], g[MAXN], h[MAXN];
int st[MAXN], ans, lim[MAXN];

void dfs(int x, int fa) {
    st[x] = 1e9, sz[x] = 1, lim[x] = 0;
    for (int y : e[x])
        if (y != fa) dfs(y, x), chkmn(st[x], st[y]), sz[x] += sz[y];
    if (st[x] > 1e8) return st[x] = 1, f[x][0] = 1, void();
    st[x]++;
    memset(g, 0, sizeof g); g[0] = 1;
    int s = 0, sums = 0;
    for (int y : e[x]) {
        if (y == fa) continue;
        sums += st[y];
        for (int i = 0; i <= s; i++) h[i] = g[i], g[i] = 0;
        for (int i = 0; i <= s; i++)
            for (int j = 0; j <= lim[y]; j++) Fplus(g[i + j], 1ll * h[i] * f[y][j] % mod);
        s += lim[y];
    }
    for (int y : e[x]) {
        if (y == fa) continue;
        for (int i = 0; i <= s; i++) h[i] = g[i], g[i] = 0;
        int inv0 = qpow(f[y][0], mod - 2);
        for (int i = 0; i <= s - lim[y]; i++) {
            for (int j = 1; j <= lim[y] && j <= i; j++) Fminus(h[i], 1ll * f[y][j] * g[i - j] % mod);
            g[i] = 1ll * h[i] * inv0 % mod;
        }
        for (int i = s - lim[y] + 1; i <= s; i++) g[i] = 0;
        for (int i = 0; i <= s - lim[y]; i++)
            for (int j = 0; j <= lim[y]; j++) {
                int pro = 1ll * g[i] * f[y][j] % mod * (j + st[y]) % mod * inv[i + j + sums] % mod, v = st[y] + j + 1 - st[x];
                Fplus(f[x][v], pro), Fplus(ans, 1ll * pro * (sz[x] - 1 - sz[y]) % mod), chkmx(lim[x], v);
            }
        for (int i = 0; i <= s; i++) h[i] = 0;
        for (int i = 0; i <= s - lim[y]; i++)
            for (int j = 0; j <= lim[y]; j++) Fplus(h[i + j], 1ll * g[i] * f[y][j] % mod);
        for (int i = 0; i <= s; i++) g[i] = h[i];
    }
}

int work() {
    n = read();
    for (int i = 1; i <= n; i++) e[i].clear();
    for (int i = 1; i < n; i++) {
        int u = read(), v = read();
        e[u].pb(v), e[v].pb(u);
    }
    memset(f, 0, sizeof f);
    ans = 0, dfs(1, 0);
    return ans;
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    read(); int t = read();
    inv[1] = 1;
    for (int i = 2; i < MAXN; i++) inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
    while (t--) printf("%d\n", work());
    return 0;
}