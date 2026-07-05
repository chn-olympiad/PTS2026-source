#include <bits/stdc++.h>
#define LL long long
#define ULL unsigned long long
#define LLL __int128
#define pii pair<int, int>
#define fi first
#define se second
#define mkp make_pair
#define sz(x) (int)x.size()
#define pb push_back
using namespace std;

LL read() {
    LL s = 0, f = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') f = (ch == '-' ? -1 : 1), ch = getchar();
    while (ch >= '0' && ch <= '9') s = (s << 1) + (s << 3) + (ch ^ 48), ch = getchar();
    return s * f;
}

template<typename T> void chkmn(T &x, T y) {x = y < x ? y : x;}
template<typename T> void chkmx(T &x, T y) {x = x < y ? y : x;}

const int MAXN = 1e5 + 5, lim = 200, MAXL = lim + 5;

int c, n, dep[MAXN], rt;
vector<int> e[MAXN];
int f[MAXN][MAXL];
int fa[MAXN];

void dfs2(int x, int fat) {
    fa[x] = fat, dep[x] = dep[fat] + 1;
    for (int y : e[x])
        if (y != fat) dfs2(y, x);
}

void dfs(int x, int fa) {
    int ch = 0;
    for (int y : e[x]) {
        if (y == fa) continue;
        dfs(y, x), ch = 1;
        for (int i = 0; i <= lim; i++) f[x][i + 1] += f[y][i];
    }
    if (!ch) f[x][0] = 1;
}

bool cmp(int x, int y) {
    for (int i = lim; i; i--) {
        if (f[x][i] > f[y][i]) return 1;
        if (f[x][i] < f[y][i]) return 0;
    }
    return 0;
}

int calc(int x, int y) {
    int ans = 0;
    while (dep[x] > dep[y]) ans++, x = fa[x];
    while (dep[x] < dep[y]) ans++, y = fa[y];
    while (x != y) ans += 2, x = fa[x], y = fa[y];
    return ans + 1;
}

vector<int> get(int x, int y) {
    vector<int> a;
    while (dep[x] > dep[y]) a.pb(x), x = fa[x];
    while (dep[x] < dep[y]) a.pb(y), y = fa[y];
    while (x != y) a.pb(x), a.pb(y), x = fa[x], y = fa[y];
    a.pb(x);
    return a;
}

int F(int x, int y) {
    if (x == y) return 1;
    if (x == rt || y == rt) return 2;
    return 3;
}

int main() {
    freopen("industry.in", "r", stdin);
    freopen("industry.out", "w", stdout);
    c = read(), n = read();
    for (int i = 1; i < n; i++) {
        int u = read(), v = read();
        e[u].pb(v), e[v].pb(u);
    }
    for (int i = 1; i <= n; i++)
        if (sz(e[i]) == n - 1) rt = i;
    dfs2(1, 0);
    int q = read();
    for (int I = 1; I <= q; I++) {
        int s = read(), t = read(), ox = read(), oy = read(), r = read();
        if (c == 2) {
            int ans = 0;
            if (!ox && !oy) ans = s == t;
            else if (ox && oy) ans = calc(s, t);
            else ans = 1;
            printf("%d\n", ans);
            continue;
        }
        if (c == 1) {
            vector<int> path = get(s, t), v1, v2;
            if (ox) v1 = path;
            else v1 = {s};
            if (oy) v2 = path;
            else v2 = {t};
            int ans = 0;
            for (int x : v1)
                for (int y : v2) ans += F(x, y) <= r;
            printf("%d\n", ans);
            continue;
        }
        if (!ox && !oy) {
            for (int i = 1; i <= n; i++)
                for (int j = 0; j <= lim; j++) f[i][j] = 0;
            dfs(s, 0);
            int cnt = 1;
            for (int i = 1; i <= n; i++)
                if (i != t) cnt += cmp(i, t);
            printf("%d\n", cnt <= r);
            continue;
        }
    }
    return 0;
}