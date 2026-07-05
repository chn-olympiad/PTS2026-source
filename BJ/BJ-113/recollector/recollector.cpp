//recollector
#include <cstdio>
#include <cstring>
using namespace std;

//#define DEBUG

#ifndef DEBUG
char buf[1 << 21], *p1 = buf, *p2 = buf, buf_[1 << 21], *pp = buf_;
#define gc() ((p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 1 << 21, stdin), p1 == p2)) ? EOF : *p1++)
#define pc(c) (((pp - buf_ == (1 << 21)) ? (fwrite(buf_, 1, 1 << 21, stdout), pp = buf_) : pp), *pp++ = (c))
#define fl() (fwrite(buf_, 1, pp - buf_, stdout), pp = buf_, 0)
#else
#define gc() getchar()
#define pc(c) putchar(c)
#define fl() 0
#endif // DEBUG
template <typename T>
T read() {T x = 0; int f = 1; char c = gc(); while (c < '0' || c > '9') {if (c == '-') f = -1; c = gc();} while (c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + (c ^ 48); c = gc();} return x * f;}
template <typename T>
void write(T x) {if (x < 0) {pc('-'); x = -x;} if (x > 9) write(x / 10); pc('0' + x % 10);}
template <typename T>
void writeln(T x) {write(x); pc('\n');}
template <typename T>
void write(T x, char c) {write(x); pc(c);}
template <typename T>
T min_(T x, T y) {return x < y ? x : y;}
template <typename T>
T max_(T x, T y) {return x < y ? y : x;}

#define N 5005
#define ll long long
#define MOD 998244353
int _, n, hd[N], vl[N << 1], nx[N << 1], cnt_edge = 1;
void add_edge(int u, int v) {
    vl[++cnt_edge] = v;
    nx[cnt_edge] = hd[u];
    hd[u] = cnt_edge;
}
ll exgcd(ll x, ll y, ll &L, ll &R) {
    if (y == 0) {L = 1; R = 0; return x;}
    ll L_, R_; ll ans = exgcd(y, x % y, L_, R_);
    L = R_; R = L_ - x / y * R_;
    return ans;
}
ll inv(ll x) {ll L, R; exgcd(x, MOD, L, R); return (L % MOD + MOD) % MOD;}
ll f[N][N], g[N];
int dep[N], mxdep[N], siz[N];
int res[N], cnt = 0;
ll pre[N][N], suc[N][N], h[N][N];
void dfs(int u, int fa) {
    dep[u] = dep[fa] + 1;
    mxdep[u] = 1; siz[u] = 1;
    for (int i = hd[u]; i; i = nx[i]) {
        int v = vl[i];
        if (v == fa) continue;
        dfs(v, u); mxdep[u] = max_(mxdep[u], mxdep[v] + 1);
        siz[u] += siz[v];
    } cnt = 0;
    for (int i = hd[u]; i; i = nx[i]) {
        int v = vl[i];
        if (v == fa) continue;
        res[++cnt] = v;
    } memset(pre[0], 0, sizeof(pre[0])); memset(suc[cnt + 1], 0, sizeof(suc[cnt + 1]));
    pre[0][0] = 1, suc[cnt + 1][0] = 1;
    int mx = 0;
    for (int i = 1; i <= cnt; i++) {
        int v = res[i];
        for (int j = 0; j <= mx + mxdep[v]; j++) pre[i][j] = 0;
        for (int j = 0; j <= mx; j++) {
            for (int k = 0; k <= mxdep[v]; k++) {
                pre[i][j + k] = (pre[i][j + k] + pre[i - 1][j] * f[v][k]) % MOD;
            }
        } mx += mxdep[v];
    } mx = 0;
    for (int i = cnt; i >= 1; i--) {
        int v = res[i];
        for (int j = 0; j <= mx + mxdep[v]; j++) suc[i][j] = 0;
        for (int j = 0; j <= mx; j++) {
            for (int k = 0; k <= mxdep[v]; k++) {
                suc[i][j + k] = (suc[i][j + k] + suc[i + 1][j] * f[v][k]) % MOD;
            }
        } mx += mxdep[v];
    } int mx_ = 0, mx__ = mx - mxdep[res[1]];
    for (int i = 1; i <= cnt; i++) {
        for (int j = 0; j <= mx_ + mx__; j++) h[i][j] = 0;
        for (int j = 0; j <= mx_; j++) {
            for (int k = 0; k <= mx__; k++) {
                h[i][j + k] = (h[i][j + k] + pre[i - 1][j] * suc[i + 1][k]) % MOD;
            }
        } mx_ += mxdep[res[i]]; if (i < cnt) mx__ -= mxdep[res[i + 1]];
    }
    for (int l = 1; l <= mxdep[u]; l++) f[u][l] = 0;
    if (u > 1 && nx[hd[u]] == 0) f[u][1] = 1;
    for (int i = 1; i <= cnt; i++) {
        int v = res[i];
        for (int l = 2; l <= mxdep[u] && l <= mxdep[v] + 1; l++) {
            for (int j = 0; j <= mx - mxdep[v]; j++) {
                f[u][l] = (f[u][l] + f[v][l - 1] * h[i][j] % MOD * (l - 1) % MOD * inv(j + l - 1)) % MOD;
            }
        }
    } g[u] = 0; for (int i = 1; i <= cnt; i++) g[u] = (g[u] + g[res[i]]) % MOD;
    for (int i = 1; i <= cnt; i++) {
        int v = res[i];
        for (int j = 1; j <= mxdep[v]; j++) {
            for (int k = 0; k <= mx - mxdep[v]; k++) {
                g[u] = (g[u] + (ll)(siz[u] - siz[v] - 1) * f[v][j] % MOD * h[i][k] % MOD * j % MOD * inv(j + k)) % MOD;
            }
        }
    }
    #ifdef DEBUG
    printf("res[%d]: ", u);
    for (int i = 1; i <= cnt; i++) printf("%d ", res[i]);
    puts("");
    for (int i = 0; i <= cnt + 1; i++) {
        printf("pre[%d]: ", i);
        for (int j = 0; j <= mx; j++) printf("%lld ", pre[i][j]);
        puts("");
        printf("suc[%d]: ", i);
        for (int j = 0; j <= mx; j++) printf("%lld ", suc[i][j]);
        puts("");
        printf("h[%d]: ", i);
        for (int j = 0; j <= mx; j++) printf("%lld ", h[i][j]);
        puts("");
    }
    printf("f[%d]: ", u);
    for (int l = 1; l <= mxdep[u]; l++) printf("%lld ", f[u][l]);
    puts("");
    printf("g[%d]: %lld\n", u, g[u]);
    #endif // DEBUG
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    read<int>(); _ = read<int>(); while (_--) {
        n = read<int>();
        memset(hd, 0, sizeof(hd)); cnt_edge = 1;
        for (int i = 1; i < n; i++) {
            int x, y; x = read<int>(); y = read<int>();
            add_edge(x, y); add_edge(y, x);
        } dfs(1, 0);
        writeln(g[1]);
    }

    return fl();
}
/*

g++ recollector.cpp -o recollector.exe -O2 -std=c++14 -static -Wall -Wextra -Wconversion -Wshadow
time ./recollector.exe

*/
