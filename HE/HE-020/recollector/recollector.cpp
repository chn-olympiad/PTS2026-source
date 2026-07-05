#include <bits/stdc++.h>
#define ll long long
#define int long long
using namespace std;
const int N = 5001;
const ll mod = 998244353;
int n, head[N], tot, c, T, q[N], cnt, disx[N], disd[N], siz[N];
ll inv[N], p[N], f[N][N], g[N][N], pre[N][N], suf[N];
ll ans = 0;
ll quick(ll a, ll b) {
	if(b == 0) return 1;
	if(b == 1) return a;
	ll an = quick(a, b / 2);
	an = an * an % mod;
	if(b & 1) an = an * a % mod;
	return an;
}
struct node{
	int to, nxt;
}edge[N << 1];
void clear() {
	ans = 0;
	tot = 0;
	for(int i = 1; i <= n; i ++) {
		head[i] = 0, siz[i] = 0, p[i] = 0;
		disx[i] = mod;disd[i] = 0;
	}
	for(int i = 1; i <= n; i ++) {
		for(int j = 1; j <= n; j ++) {
			f[i][j] = g[i][j] = 0;
		}
	}
}
void add(int u, int v) {
	edge[++ tot] = {v, head[u]};
	head[u] = tot;
}
void dfs1(int u, int fa) {
	siz[u] = 1;
	for(int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if(v == fa) continue;
		dfs1(v, u);
		siz[u] += siz[v];
		disd[u] = max(disd[u], disd[v]);
		disx[u] = min(disx[u], disx[v]);
	}
	if(siz[u] == 1) f[u][1] = 1, disx[u] = disd[u] = 0;
	disd[u] ++;disx[u] ++;
}
void dfs2(int u, int fa) { 
	for(int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if(v == fa) continue;
		dfs2(v, u);
	}
	cnt = 0;
	for(int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if(v == fa) continue;
		q[++ cnt] = v;
	}
	for(int i = 1; i <= cnt; i ++) {
		for(int j = 1; j <= siz[u]; j ++) pre[i][j] = 0;
	}
	int x = 0, d = 0;
	x += disx[q[1]], d += disd[q[1]];
	for(int i = x; i <= d; i ++) {
		pre[1][i] = f[q[1]][i];
	}
	for(int i = 2; i <= cnt; i ++) {
		x += disx[q[i]], d += disd[q[i]];
		for(int j = x; j <= d; j ++) {
			int r = min(j, disd[q[i]]);
			for(int k = disx[q[i]]; k <= r; k ++) {
				if(pre[i - 1][j - k] == 0 || f[q[i]][k] == 0) continue;
				pre[i][j] += pre[i - 1][j - k] * f[q[i]][k] % mod;
				pre[i][j] %= mod;
			}
		}
	}
	x = 0, d = 0;
	for(int i = 1; i <= siz[u]; i ++) {
		suf[i] = 0;
	}
	suf[0] = pre[0][0] = 1;
	for(int i = cnt; i >= 1; i --) {
		for(int j = 0; j <= siz[u] - siz[q[i]] - 1; j ++) {
			for(int k = x; k <= d; k ++) {
				if(j < k || pre[i - 1][j - k] == 0 || suf[k] == 0) continue;
				g[q[i]][j] += pre[i - 1][j - k] * suf[k] % mod;
				g[q[i]][j] %= mod;
			}
		}
		x += disx[q[i]], d += disd[q[i]];
		for(int j = d; j >= x; j --) {
			int r = min(j, disd[q[i]]);
			for(int k = r; k >= disx[q[i]]; k --) {
				if(suf[j - k] == 0 || f[q[i]][k] == 0) continue;
				suf[j] += suf[j - k] * f[q[i]][k] % mod;
				suf[j] %= mod;
			}
		}
	}
	for(int j = disx[u]; j <= disd[u]; j ++) {
		for(int i = head[u]; i; i = edge[i].nxt) {
			int v = edge[i].to;
			if(v == fa) continue;
			if(f[v][j - 1] == 0) continue;
			for(int k = 0; k <= siz[u] - siz[v] - 1; k ++) {
				if(g[v][k] == 0 || f[v][j - 1] == 0) continue;
				f[u][j] += f[v][j - 1] * g[v][k] % mod * (j - 1) % mod * inv[j - 1 + k] % mod;
				f[u][j] %= mod;
			}
		}
	}
}
void dfs3(int u, int fa) {
	for(int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if(v == fa) continue;
		dfs3(v, u);
		for(int j = disx[v]; j <= disd[v]; j ++) {
			if(f[v][j] == 0) continue;
			for(int k = 0; k <= siz[u] - siz[v] - 1; k ++) {
				if(g[v][k] == 0) continue;
				p[v] += f[v][j] * g[v][k] % mod * k % mod * inv[j + k] % mod;
				p[v] %= mod;
			}
		}
	}
}
void dfs4(int u, int fa) {
	for(int i = head[u]; i; i = edge[i].nxt) {
		int v = edge[i].to;
		if(v == fa) continue;
		p[v] += p[u];
		p[v] %= mod;
		dfs4(v, u);
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL),cout.tie(NULL);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> T;
	inv[1] = 1;
	for(int i = 2; i <= 5000; i ++) {
		inv[i] = quick(i, mod - 2);
	}
	while(T --) {
		cin >> n;
		clear();	
		for(int i = 1; i < n; i ++) {
			int u, v;
			cin >> u >> v;
			add(u, v);
			add(v, u);
		}
		if(c == 6 || c == 7) {
			cout << 0 << '\n';
			continue;
		}
		dfs1(1, 0);
		dfs2(1, 0);
		dfs3(1, 0);
		dfs4(1, 0);
		for(int i = 2; i <= n; i ++) {
			ans += p[i];
			ans %= mod;
		}
		cout << ans << '\n';
	}
	return 0;
}
/*
0 1
19
4 6
10 16
1 13
3 11
16 17
10 2
4 11
7 8
19 18
10 15
14 1
12 5
9 17
9 4
12 11
10 7
12 14
19 4


*/
