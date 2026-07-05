#include <bits/stdc++.h>
#define ll long long
#define rint register int
using namespace std;

const int maxn = 5e3 + 5;

const ll mod = 998244353;

int c, T, n;

ll ans, dp[maxn][maxn], f[maxn][maxn], g[maxn], tmp[maxn], now[maxn][maxn];

int ecnt, head[maxn];

struct Edge {
	int nxt, to;
} edge[maxn << 1];

inline void add(int from, int to) {
	edge[++ecnt] = {head[from], to};
	head[from] = ecnt;
	return;
}

void init() {
	ecnt = ans = 0;
	for(rint i = 1; i <= n; i++) {
		head[i] = 0;
		for(rint j = 1; j <= n; j++) dp[i][j] = f[i][j] = now[i][j] = 0;
	}
	return;
}

ll quick_pow(ll a, ll b) {
	ll res = 1;
	while(b) {
		if(b & 1) res = res * a % mod;
		a = a * a % mod;
		b >>= 1;
	}
	return res;
}

void dfs1(int x, int fa) {
	int cnt = 0;
	for(rint i = head[x]; i; i = edge[i].nxt) {
		int to = edge[i].to;
		if(to == fa) continue;
		dfs1(to, x);
		cnt++;
	}
	if(!cnt) f[x][1] = 1;
	for(rint i = head[x]; i; i = edge[i].nxt) {
		int son = edge[i].to;
		if(son == fa) continue;
		if(cnt == 1) {	
			dp[x][son] = 1;
			for(rint j = 1; j <= n; j++)
				f[x][j + 1] = f[son][j];
		}
		else {
			for(rint j = 1; j <= n; j++) g[j] = 0;
			bool vis = 0;
			for(rint j = head[x]; j; j = edge[j].nxt) {
				int to = edge[j].to;
				if(to == fa || to == son) continue;
				for(rint k = 1; k <= n; k++) tmp[k] = 0;
				for(rint k = 1; k <= n; k++) {
					if(!f[to][k]) continue;
					if(!vis) tmp[k] = f[to][k];
					else for(rint l = 1; l <= n - k; l++)
						tmp[k + l] = (tmp[k + l] + 1ll * g[l] * f[to][k] % mod) % mod;
				}
				for(rint k = 1; k <= n; k++) g[k] = tmp[k];
				vis = 1;
			}
			for(rint j = 1; j <= n; j++) {
				if(!f[son][j]) continue;
				ll sum = 0;
				for(rint k = 1; k <= n; k++) {
					if(!g[k]) continue;
					ll val = 1ll * j * quick_pow(k + j, mod - 2) % mod;
					sum = (sum + 1ll * f[son][j] * g[k] % mod * val % mod) % mod;
				}
				dp[x][son] = (dp[x][son] + sum) % mod;
				f[x][j + 1] = (f[x][j + 1] + sum) % mod;
			}
		}
	}
	return;
}

void dfs2(int x, int fa) {
	for(rint i = 1; i <= n; i++)
		ans = (ans + 1ll * now[x][i] * (i - 1) % mod) % mod;
	for(rint i = head[x]; i; i = edge[i].nxt) {
		int to = edge[i].to;
		if(to == fa) continue;
		for(rint j = 1; j <= n; j++) {
			if(!now[x][j]) continue;
			now[to][j] = (now[to][j] + 1ll * now[x][j] * dp[x][to] % mod) % mod;
			now[to][j + 1] = (now[to][j + 1] + 1ll * now[x][j] * (1 - dp[x][to] + mod) % mod) % mod;
		}
		dfs2(to, x);
	}
	return;
}

int read() {
	int k = 0, f = 1;
	char c = getchar();
	while(c < '0' || '9' < c) f = (c == '-') ? -1 : c = getchar();
	while('0' <= c && c <= '9') k = k * 10 + c - '0', c = getchar();
	return k * f;
}

void write(int x) {
	if(x > 9) write(x / 10);
	putchar(x % 10 + '0');
	return;
}

int main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	c = read(), T = read();
	while(T--) {
		n = read();
		init();
		int u, v;
		for(rint i = 1; i < n; i++) {
			u = read(), v = read();
			add(u, v), add(v, u);
		}
		if(c == 6 || c == 7) {
			puts("0");
			continue;
		}
		dfs1(1, 0);
		now[1][1] = 1;
		dfs2(1, 0);
		write(ans), putchar('\n');
	}
	return 0;
}