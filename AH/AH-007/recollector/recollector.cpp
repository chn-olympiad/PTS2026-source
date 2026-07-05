#include <bits/stdc++.h>
#define ll long long
using namespace std;
inline ll Read() {
    int sig = 1; ll x = 0; char c = getchar();
    while(!isdigit(c)) { if(c == '-') sig = -1; c = getchar(); }
    while(isdigit(c)) x = (x << 3) + (x << 1) + (c ^ '0'), c = getchar();
    return x * sig;
}
void Write(ll x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) Write(x / 10);
    putchar(x % 10 + 48);
}
const int N = 5005;
const ll Mod = 998244353;
int n, siz[N], dep[N];
ll f[N][N], g[N], h[N], res[N], inv[N];
vector<int> e[N];
inline void Add(ll &x, ll y) { x += y; if(x >= Mod) x -= Mod; }
inline ll QuickPow(ll x, ll y, ll Mod) {
    ll res = 1;
    while(y) {
        if(y & 1) res = res * x % Mod;
        x = x * x % Mod, y >>= 1;
    }
    return res;
}
void Dfs(int u, int fa) {
    // cerr << "Dfs " << u << ' ' << fa << endl;
    int i, j, cur = 0; bool leaf = true;
    dep[u] = 1, siz[u] = 1;
    for(auto v : e[u]) if(v != fa) Dfs(v, u), siz[u] += siz[v], leaf = false;
    if(leaf) {
        f[u][1] = 1, g[0] = 0;
        // cerr << u << " : " << endl;
        // for(i = 1; i <= dep[u]; i++) cerr << f[u][i] << ' ';
        // cerr << endl;
        return ;
    }
    g[0] = 1;
    for(auto v : e[u]) if(v != fa) {
        dep[u] = max(dep[u], dep[v] + 1);
        for(i = cur; i >= 0; i--) if(g[i]) {
            for(j = dep[v]; j; j--) if(f[v][j]) Add(g[i + j], g[i] * f[v][j] % Mod);
            g[i] = 0;
        }
        cur += dep[v];
    }
    // cerr << "g[" << u << "] : \n";
    // for(i = 1; i <= cur; i++) cerr << g[i] << ' ';
    // cerr << endl;
    for(i = 1; i <= dep[u]; i++) f[u][i] = 0;
    for(auto v : e[u]) if(v != fa) {
        int d = 0;
        while(!f[v][d]) d++;
        ll _inv = QuickPow(f[v][d], Mod - 2, Mod);
        for(i = 1; i <= cur; i++) h[i] = g[i];
        for(i = d; i <= cur; i++) if(g[i]) {
            ll t = g[i];
            for(j = d + 1; j <= dep[v]; j++) if(i - j >= 0) { if(f[v][j]) Add(t, Mod - g[i - j] * f[v][j] % Mod); }
            else break;
            Add(g[i - d], t * _inv % Mod), g[i] = 0;
        }
        cur -= dep[v];
        for(i = 0; i <= cur; i++) if(g[i]) {
            for(j = 1; j <= dep[v]; j++) if(f[v][j]) {
                ll t = inv[i + j] * f[v][j] % Mod * g[i] % Mod;
                Add(res[v], 1ll * i * t % Mod), Add(f[u][j + 1], 1ll * j * t % Mod);
            }
        }
        cur += dep[v];
        for(i = 1; i <= cur; i++) g[i] = h[i];
    }
    for(i = 0; i <= cur; i++) g[i] = 0;
    // cerr << u << " : " << endl;
    // for(i = 1; i <= dep[u]; i++) cerr << f[u][i] << ' ';
    // cerr << endl;
}
void Solve() {
    int i; n = Read(), inv[1] = 1;
    for(i = 1; i <= n; i++) e[i].clear(), res[i] = 0;
    for(i = 2; i <= n; i++) inv[i] = Mod - Mod / i * inv[Mod % i] % Mod;
    for(i = 1; i < n; i++) { int u = Read(), v = Read(); e[u].emplace_back(v), e[v].emplace_back(u); }
    ll ans = 0; Dfs(1, 0);
    for(i = 1; i <= n; i++) Add(ans, res[i] * siz[i] % Mod);
    Write(ans), putchar('\n');
}
int main() {
    freopen("recollector.in", "r", stdin), freopen("recollector.out", "w", stdout);
    int c = Read(), T = Read();
    while(T--) Solve();
}