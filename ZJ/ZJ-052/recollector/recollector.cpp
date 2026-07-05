#include <bits/stdc++.h>
#define em emplace_back
using namespace std;

const int N = 5005, P = 998244353;
int n, sz[N], de[N];
vector<int> e[N];

struct pint {
    int v; pint(int x = 0): v(x) { }
    pint operator + (const pint& x) const { return pint(v + x.v >= P ? v + x.v - P : v + x.v); }
    pint operator - (const pint& x) const { return pint(v - x.v < 0 ? v - x.v + P : v - x.v); }
    pint operator - () const { return pint(v == 0 ? 0 : P - v); }
    pint operator * (const pint& x) const { return pint(1ll * v * x.v % P); }
    pint& operator += (const pint& x) { v += x.v; if (v >= P) v -= P; return *this; }
    pint& operator -= (const pint& x) { v -= x.v; if (v < 0) v += P; return *this; }
    pint& operator *= (const pint& x) { v = 1ll * v * x.v % P; return *this; }
} p[N][N], tmp[N], inv[N], f[N], tmp2[N], tmp1[N];

pint Pow(pint base, int power) {
    pint res = 1;
    for (; power; base *= base, power >>= 1) if (power & 1) res *= base;
    return res;
}

pint Inv(pint base) { return Pow(base, P - 2); }

void Conv(pint *a, int la, pint *b, int lb) {
    for (int i = la; i >= 0; --i) {
        for (int j = lb; j >= 1; --j)
            a[i + j] += a[i] * b[j];
        a[i] *= b[0];
    }
}

void iConv(pint *a, int la, pint *b, int lb, pint *c) {
    while (b[lb].v == 0) --lb;
    for (int i = 0; i <= la; ++i) tmp2[i] = a[i];
    for (int i = la - lb; i >= 0; --i) {
        c[i] = tmp2[i + lb] * Inv(b[lb]);
        for (int j = 0; j <= lb; ++j)
            tmp2[i + j] -= c[i] * b[j];
    }
    // bool ok = true;
    // for (int i = 0; i <= la; ++i)
    //     if (tmp2[i].v) ok = false;
    // if (!ok) printf("c");
}

void dfs0(int u, int fa) {
    sz[u] = 1; de[u] = 1;
    f[u] = 0;
    for (const auto& v: e[u]) {
        if (v == fa) continue;
        dfs0(v, u);
        sz[u] += sz[v]; de[u] = max(de[u], de[v] + 1);
    }
    for (int i = 0; i <= de[u]; ++i) p[u][i] = 0;

    int s0 = 0;
    tmp[0] = 1;
    for (int i = 1; i <= sz[u]; ++i) tmp[i] = 0;
    for (const auto& v: e[u]) {
        if (v == fa) continue;
        Conv(tmp, s0, p[v], de[v]);
        s0 += de[v];
    }

    for (const auto& v: e[u]) {
        if (v == fa) continue;
        iConv(tmp, s0, p[v], de[v], tmp1);
        for (int i = 0; i <= s0 - de[v]; ++i)
            for (int j = 1; j <= de[v]; ++j) {
                p[u][j + 1] += tmp1[i] * p[v][j] * inv[i + j] * pint(j);
                f[v] += tmp1[i] * p[v][j] * inv[i + j] * pint(j);
            }
    }

    /*
    for (const auto& v: e[u]) {
        if (v == fa) continue;
        for (int i = 1; i <= sz[u]; ++i) tmp[i] = 0;
        tmp[0] = 1;
        int s0 = 0;

        for (const auto& w: e[u]) {
            if (w == fa || w == v) continue;
            Conv(tmp, s0, p[w], de[w]);
            s0 += de[w];
        }

        for (int i = 0; i <= s0; ++i)
            for (int j = 1; j <= de[v]; ++j) {
                p[u][j + 1] += tmp[i] * p[v][j] * inv[i + j] * pint(j);
                f[v] += tmp[i] * p[v][j] * inv[i + j] * pint(j);
            }
    }
    */

    if (sz[u] == 1) p[u][1] = 1;
}

void solve() {
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i) e[i].clear();
    for (int i = 1; i < n; ++i) {
        int u, v; scanf("%d%d", &u, &v);
        e[u].em(v); e[v].em(u);
    }
    dfs0(1, 0);

    pint ans;
    for (int i = 2; i <= n; ++i) {
        ans += pint(sz[i]) * (pint(1) - f[i]);
    }
    printf("%d\n", ans.v);
}

void init() {
    inv[1] = 1;
    for (int i = 2; i <= N; ++i) {
        inv[i] = -inv[P % i] * pint(P / i);
    }
}

int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);

    int c, t; scanf("%d%d", &c, &t);
    init();
    while (t--) solve();
    return 0;
}

