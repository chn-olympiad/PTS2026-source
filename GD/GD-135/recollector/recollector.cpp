#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 5005, mod = 998244353;
int n;
vector<int> e[N];
int ans, l[N][N], g[N], f[N], sz[N], p[N], inv[N];
int qpow(int a, int b) {
	int res = 1;
	while(b) {
		if(b & 1) res = res*a%mod;
		a = a*a%mod;
		b >>= 1;
	}	
	return res;
}
void dfs(int u, int fa) {
	sz[u] = 1;
	if((e[u].size()-(!!fa)) == 0) {
		l[u][1] = 1;
		return;
	}

	for(int v : e[u]) {
		if(v == fa) continue;
		dfs(v, u);
		sz[u] += sz[v];
	}
	
	for(int w : e[u]) {
		if(w == fa) continue;
		g[0] = 1;
		for(int i = 1; i <= sz[u]; i++) g[i] = 0;
		int siz = 0;
		for(int v : e[u]) {
			if(v == fa) continue;
			if(v == w) continue;
			siz += sz[v];
			for(int i = siz; i >= 0; i--) {
				g[i] = 0;
				for(int j = 1; j <= sz[v]; j++) {
					if(j > i) break;
					g[i] += g[i-j]*l[v][j]%mod;
					g[i] %= mod;
				}
			}
		}
		for(int j = 0; j <= siz; j++) {
			if(g[j] == 0) continue;
			for(int i = 1; i <= sz[w]; i++) {
				l[u][i+1] += l[w][i]*g[j]%mod*i%mod*inv[i+j]%mod;
				l[u][i+1] %= mod;
				p[w] += l[w][i]*g[j]%mod*i%mod*inv[i+j]%mod;
				p[w] %= mod;
			}
		}
	}
}
void getans(int u, int fa) {
	if(u != 1) f[u] = (f[fa]+1-p[u])%mod;
	ans += f[u], ans %= mod;
	for(int v : e[u]) {
		if(v == fa) continue;
		getans(v, u);
	}
}
void sol() {
	ans = 0;
	dfs(1, 0);
	getans(1, 0);
	cout << (ans+mod)%mod << '\n';
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	for(int i = 1; i < N; i++)
		inv[i] = qpow(i, mod-2);
	int c, t;
	cin >> c >> t;
	while(t--) {
		cin >> n;
		for(int i = 0; i <= n; i++)  {
			e[i].clear();
			f[i] = sz[i] = p[i] = 0;
			for(int j = 0; j <= n; j++)
				l[i][j] = 0;
		}
		for(int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			e[u].emplace_back(v);
			e[v].emplace_back(u);
		}
		sol();
	}
	return 0;
}
