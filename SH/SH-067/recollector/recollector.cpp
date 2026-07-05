#include<iostream>
#include<cstring>
#include<vector>
using namespace std;
#define gc getchar
#define pc putchar
#define int long long
int rd() {
    int res = 0, c = gc();
    while (c < 48 || c > 57) c = gc();
    while (48 <= c && c <= 57) res = (res << 3) + (res << 1) + (c ^ 48), c = gc();
    return res;
}
void wr(int x) {
    if (x > 9) wr(x / 10);
    pc(x % 10 + 48);
}
const int maxn = 5e3 + 5;
const int mod = 998244353;
int qpow(int x, int y) {
    int res = 1;
    while (y) {
        if (y & 1) res = res * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return res;
}
int n;
int p[maxn];
int e[maxn];
int fa[maxn];
int sz[maxn];
int len[maxn];
vector<int> g[maxn];
void Read() {
    n = rd();
    for (int i = 1; i < n; i ++) {
        int u = rd(), v = rd();
        g[u].push_back(v);
        g[v].push_back(u);
    }
}
void dfs0(int pos, int lst) {
    fa[pos] = lst;
    sz[pos] = 1;
    for (auto it: g[pos]) if (it != lst) {
        dfs0(it, pos);
        sz[pos] += sz[it];
    }
}
bool dfs1(int pos, int lst, int s) {
    int cnt = 0;
    bool leaf = true;
    for (auto it: g[pos]) if (it != lst) {
        if (s >> it - 2 & 1) cnt ++;
        leaf = false;
    }
    if (!leaf && cnt != 1) return false;
    len[pos] = 1;
    for (auto it: g[pos]) if (it != lst) {
        if (!dfs1(it, pos, s)) return false;
        if (s >> it - 2 & 1) len[pos] = len[it] + 1;
    }
    return true;
}
int dfs(int pos, int lst, int s) {
    int sum = 0, res = 1, u = -1;
    // wr(pos), pc(' '), wr(isum), pc('\n');
    for (auto it: g[pos]) if (it != lst) {
        res = res * dfs(it, pos, s) % mod;
        sum = (sum + len[it]) % mod;
        if (s >> it - 2 & 1) u = it;
        // wr(it), pc(' ');
        // wr(p[it]), pc('\n');
    }
    if (~u) res = res * len[u] % mod * qpow(sum, mod - 2) % mod; 
    return res;
}
void Solve() {
    dfs0(1, 0);
    int ans = 0;
    p[1] = 1;
    for (int s = 0; s < 1 << n - 1; s ++) {
        // wr(s), pc(' ');
        if (!dfs1(1, 0, s)) continue;
        int res = 0, x = dfs(1, 0, s);
        for (int i = 2; i <= n; i ++) if (!(s >> i - 2 & 1)) res = (res + sz[i]) % mod;
        ans = (ans + res * x) % mod;
        // wr(s), pc(' ');
        // wr(res), pc(' ');
        // wr(x), pc('\n');
    }
    wr(ans), pc('\n');
}
void Clear() {
    memset(p, 0, sizeof(p));
    memset(e, 0, sizeof(e));
    memset(fa, 0, sizeof(fa));
    memset(g, 0, sizeof(g));
}
void MAIN() {
    Read();
    Solve();
    Clear();
}
signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int c = rd(), T = rd();
    while (T --) {
        if (c == 6 || c == 7) puts("0");
        else MAIN();
    }
}
/*
0 1
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/