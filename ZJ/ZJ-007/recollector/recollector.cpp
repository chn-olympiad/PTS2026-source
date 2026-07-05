#include<bits/stdc++.h>
using namespace std;
#define int long long
#define pr pair<int, int>
#define pb push_back
#define mid (l + r) / 2
#define ls num << 1
#define rs num << 1 | 1

inline int read() {
    int x = 0, m = 1;
    char ch = getchar();
    while (!isdigit(ch)) {
        if (ch == '-') m = -1;
        ch = getchar();
    }
    while (isdigit(ch)) {
        x = x * 10 + ch - 48;
        ch = getchar();
    }
    return x * m;
}

inline void write(int x) {
    if (x < 0) {
        putchar('-');
        write(-x);
        return;
    }
    if (x >= 10) write(x / 10);
    putchar(x % 10 + '0');
}

const int N = 5005, mod = 998244353;

void Add(int &x, int y) {
    x += y;
    if (x >= mod) x -= mod;
}

void Sub(int &x, int y) {
    x -= y;
    if (x < 0) x += mod;
}

int add(int x, int y) {
    return ((x += y) >= mod) ? (x - mod) : x;
}

vector<int> v[N];
int f[N][N], len[N], w[N], g[N], h[N], inv[N], ans[N];

int qpow(int x, int y) {
    int a = 1;
    while (y) {
        if (y & 1) a = a * x % mod;
        x = x * x % mod;
        y /= 2;
    }
    return a;
}

void dfs(int ro, int fa) {
    len[ro] = 1;
    int p = 0;
    for (auto u : v[ro]) {
        if (u == fa) continue;
        p = 1;
        dfs(u, ro);
        if (len[ro] < len[u] + 1) len[ro] = len[u] + 1;
    }
    if (!p) {
        f[ro][1] = 1;
        return;
    }
    memset(g, 0, sizeof(g));
    memset(h, 0, sizeof(h));
    int sum = 0;
    g[0] = 1;
    for (auto u : v[ro]) {
        if (u == fa) continue;
        for (int j = 0; j <= sum; j++) for (int i = 1; i <= len[u]; i++) Add(h[i + j], g[j] * f[u][i] % mod);
        sum += len[u];
        for (int j = 0; j <= sum; j++) g[j] = h[j], h[j] = 0;
    }
    for (auto u : v[ro]) {
        if (u == fa) continue;
        int iv = qpow(f[u][len[u]], mod - 2);
        w[u] = 1;
        for (int j = 0; j <= sum; j++) h[j] = g[j];
        for (int j = sum - len[u]; j >= 0; j--) {
            int res = h[j + len[u]] * iv % mod;
            for (int i = 1; i < len[u]; i++) Sub(h[j + i], res * f[u][i] % mod);
            for (int i = 1; i <= len[u]; i++) {
                int val = res * f[u][i] % mod * i % mod * inv[i + j] % mod;
                Sub(w[u], val);
                Add(f[ro][i + 1], val);
            }
        }
    }
}

void calc(int ro, int fa) {
    for (auto u : v[ro]) {
        if (u == fa) continue;
        ans[u] = add(ans[ro], w[u]);
        calc(u, ro);
    }
}

void solve() {
    int n = read();
    for (int i = 1; i < n; i++) {
        int x = read(), y = read();
        v[x].pb(y), v[y].pb(x);
    }
    inv[0] = inv[1] = 1;
    for (int i = 2; i <= n; i++) inv[i] = (mod - mod / i) * inv[mod % i] % mod;
    dfs(1, 0);
    calc(1, 0);
    int Ans = 0;
    for (int i = 1; i <= n; i++) Add(Ans, ans[i]);
    write(Ans);
    putchar('\n');
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= len[i]; j++) f[i][j] = 0;
        vector<int> ().swap(v[i]);
        ans[i] = 0;
    }
}

signed main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int zysAKIOI = read(), t = read();
    while (t--) solve();
}