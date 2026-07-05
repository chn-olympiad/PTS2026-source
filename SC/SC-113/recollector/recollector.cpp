#include <bits/stdc++.h>
#define ll long long
char *p1, *p2, buf[100000];
#define getchar() (p1 == p2 && (p2 = (p1 = buf) + fread(buf, 1, 100000, stdin), p1 == p2) ? EOF : *p1++)
using namespace std;

template <typename T> void read(T &x) {
    x = 0; char ch = getchar(); int f = 1;
    while (!isdigit(ch)) f = (ch == '-') ? -1 : f, ch = getchar();
    while (isdigit(ch)) x = x * 10 + (ch & 15), ch = getchar();
    x *= f;
}

const int N = 5005, M = N * 2, mod = 998244353;
int c, n, sz[N], f[N], g[N], pr[N][N], ans[N];
int inv[N], hd[N], to[M], nxt[M], ce;

int md(int x) {
	return x >= mod ? x - mod : x;
}
void adde(int u, int v) {
    to[++ce] = v, nxt[ce] = hd[u], hd[u] = ce;
}

int qpow(int a, int b) {
	int x = 1; while (b) {
		if (b & 1) x = (ll)x * a % mod;
		a = (ll)a * a % mod, b >>= 1;
	}
	return x;
}
int getinv(int x) {
	return qpow(x, mod - 2);
}

void dfs(int u, int fa) {
	bool son = 0;
    for (int _ = hd[u], v; _; _ = nxt[_]) {
        if ((v = to[_]) != fa) dfs(v, u), son = 1;
    }
    for (int i = 0; i <= n; i++) pr[u][i] = 0;
    if (!son) {
    	sz[u] = pr[u][1] = 1; return ;
	}
    
    f[0] = sz[u] = 1;
    for (int i = 1; i <= sz[u]; i++) f[i] = 0;
    for (int _ = hd[u], v; _; _ = nxt[_]) {
    	if ((v = to[_]) == fa) continue;
    	for (int i = 0; i <= sz[u] + sz[v]; i++) g[i] = 0;
    	for (int i = 0; i <= sz[u]; i++) {
    		for (int j = 1; j <= sz[v]; j++) {
    			g[i + j] = (g[i + j] + (ll)f[i] * pr[v][j]) % mod;
			}
		}
		for (int i = 0; i <= sz[u] + sz[v]; i++) f[i] = g[i];
		sz[u] += sz[v];
	}
	
	for (int _ = hd[u], v; _; _ = nxt[_]) {
		if ((v = to[_]) == fa) continue;
		for (int i = 0; i <= sz[u] - sz[v]; i++) g[i] = 0;
		int d = 0;
		while (pr[v][d] == 0 && d < sz[v]) d++;
		for (int i = 0; i <= sz[u] - sz[v]; i++) {
			int w = f[i + d];
			for (int j = i + d - sz[v]; j < i; j++)
				w = (w - (ll)g[j] * pr[v][i + d - j]) % mod;
			g[i] = (ll)(w + mod) * getinv(pr[v][d]) % mod;
		}
		for (int j = 1; j <= sz[v]; j++) {
			for (int k = 0; k <= sz[u] - sz[v]; k++) {
				int w = (ll)pr[v][j] * g[k] % mod * j % mod * inv[j + k] % mod;
				pr[u][j + 1] = md(pr[u][j + 1] + w);
				ans[v] = md(ans[v] + w);
			}
		}
	}
}

void calc(int u, int fa) {
	for (int i = hd[u], v; i; i = nxt[i]) {
		if ((v = to[i]) == fa) continue;
		ans[v] = md(ans[v] + ans[u]), calc(v, u);
	}
}

void solve() {
    read(n), ce = 0;
    for (int i = 1; i <= n; i++) hd[i] = ans[i] = 0;
    for (int i = 1, u, v; i < n; i++) {
        read(u), read(v);
        adde(u, v), adde(v, u);
    }
    dfs(1, 0);
    for (int i = 2; i <= n; i++)
    	ans[i] = mod + 1 - ans[i];
    calc(1, 0);
    int tot = 0;
    for (int i = 1; i <= n; i++)
    	tot = md(tot + ans[i]);
    printf("%d\n", tot);
}

signed main() {
//	freopen("recollector1.in", "r", stdin);
//	freopen("myA.txt", "w", stdout);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	inv[1] = 1;
	for (int i = 2; i < N; i++)
		inv[i] = (ll)(mod - mod / i) * inv[mod % i] % mod;
    int T; read(c), read(T);
    while (T--) solve();
    return 0;
}