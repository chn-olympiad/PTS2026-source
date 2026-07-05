#include<bits/stdc++.h>
using namespace std;
#define I inline
#define gc getchar
#define pc putchar
#define ll long long
const int N = 5010, mod = 998244353;
int n, h[N], to[N * 2], nxt[N * 2], idx, f[N], p[N], dep[N], F[N], sum[N], sz[N];
I int read() {
    int x = 0; char ch = gc();
    while(ch < '0' || ch > '9') ch = gc();
    while(ch >= '0' && ch <= '9') x = x * 10 + (ch ^ 48), ch = gc();
    return x;
}
I void write(int x) {
    if(x < 0) pc('-'), x = -x;
    char s[15]; int tot = 0;
    if(x == 0) {pc('0'); return ;}
    while(x) {
        s[tot++] = x % 10 + '0';
        x /= 10;
    }
    while(tot--) pc(s[tot]);
}
I int Pow(int a, int b) {
    int ans = 1;
    while(b) {
        if(b & 1) ans = 1ll * ans * a % mod;
        a = 1ll * a * a % mod;
        b >>= 1;
    }
    return ans;
}
I void add(int a, int b) {
    to[idx] = b;
    nxt[idx] = h[a];
    h[a] = idx++;
}
I void dfs(int u, int fa) {
    sz[u] = 1; f[u] = 1; int S = 0; F[u] = fa;
    for(int i = h[u]; i != -1; i = nxt[i]) {
        int v = to[i]; if(v == fa) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
        sz[u] += sz[v];
        S = (S + f[v]) % mod;
    }
    int inv = Pow(S, mod - 2);
    for(int i = h[u]; i != -1; i = nxt[i]) {
        int v = to[i]; if(v == fa) continue;
        p[v] = 1ll * f[v] * inv % mod;
        f[u] = (f[u] + 1ll * f[v] * p[v] % mod) % mod;
        sum[v] = (sum[u] + 1ll * (1 + mod - p[v]) % mod * sz[v] % mod) % mod;
    }
}
int main() {
    freopen("recollector.in", "r", stdin);
    freopen("recollector.out", "w", stdout);
    int sub = read(), t = read();
    while(t--) {
        memset(h, -1, sizeof h); idx = 0;
        n = read();
        bool flag = 1;
        for(int i = 1; i < n; i++) {
            int a = read(), b = read();
            add(a, b); add(b, a);
            if(a != i || b != i + 1) flag = 0;
        }
        for(int i = 1; i <= n; i++) sum[i] = 0;
        if(flag) {
            cout << 0 << '\n';
            continue;
        }
        dfs(1, 0);
        int ans = 0;
        // for(int i = 1; i <= n; i++) cout << "i = " << i << ' ' << f[i] << ' ' << p[i] << ' ' << sum[i] << '\n';
        for(int i = 1; i <= n; i++) {
            ans = (ans + sum[i]) % mod;
        }
        write(ans); pc('\n');
    }
    return 0;
}