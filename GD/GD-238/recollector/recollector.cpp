#include <bits/stdc++.h>
using namespace std;

const int MXN = 5001;
const int MOD = 998244353;

int c, t, n;
long long ns;
vector< int > G[MXN];
int mn[MXN], siz[MXN], f[MXN][MXN];
long long invnum[MXN], g[MXN], h[MXN];

int read(){
	int x = 0;
	char c = getchar();
	for(;c < '0' || c > '9';) c = getchar();
	for(;c >= '0' && c <= '9';c = getchar()) x = (x << 1) + (x << 3) + (c ^ 48);
	return x;
}

long long qpow(long long x, int k){
	long long res = 1;
	for(;k;k >>= 1, (x *= x) %= MOD)
		if(k & 1) (res *= x) %= MOD;
	return res;
}

void dfs(int u, int fa, int dep){
	siz[u] = 1;
	(ns += dep) %= MOD;
	if((~fa) && G[u].size() == 1){
		f[u][0] = 0;
		f[u][1] = 1;
		mn[u] = 1;
		return;
	}
	int i, j;
	for(auto v : G[u])
		if(v != fa) dfs(v, u, dep + 1);
	h[0] = 1;
	h[1] = 0;
	for(auto v : G[u]){
		if(v == fa) continue;
		for(i = 0;i <= siz[u];++i) g[i] = h[i];
		for(i = 0;i <= siz[u] + siz[v];++i) h[i] = 0;
		for(i = 0;i <= siz[u];++i){
			if(g[i] == 0) continue;
			for(j = mn[v];j <= siz[v];++j) (h[i + j] += g[i] * f[v][j]) %= MOD;
		}
		siz[u] += siz[v];
	}
	for(i = 0;i <= siz[u];++i) f[u][i] = 0;
	for(auto v : G[u]){
		if(v == fa) continue;
		long long inv = qpow(f[v][mn[v]], MOD - 2);
		for(i = 0;i <= siz[u] - siz[v];++i){
			g[i] = h[i + mn[v]];
			for(j = mn[v] + 1;j <= siz[v];++j)
				if(j <= i + mn[v]) (g[i] -= g[i + mn[v] - j] * f[v][j]) %= MOD;
			(g[i] *= inv) %= MOD;
			if(g[i] == 0) continue;
			for(j = mn[v];j <= siz[v];++j){
				long long p = g[i] * f[v][j] % MOD * j % MOD * invnum[i + j] % MOD;
				(f[u][j + 1] += p) %= MOD;
				(ns -= p * siz[v]) %= MOD;
			}
		}
	}
	for(mn[u] = 0;f[u][mn[u]] == 0;) ++mn[u];
}

int main(){
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int i;
	invnum[1] = 1;
	for(i = 2;i < MXN;++i) invnum[i] = MOD - MOD / i * invnum[MOD % i] % MOD;
	c = read();
	for(t = read();t;--t){
		n = read();
		for(i = 0;i < n;++i) G[i].clear();
		for(i = 1;i < n;++i){
			int u = read() - 1, v = read() - 1;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		if(n == 1){
			puts("0");
			continue;
		}
		ns = 0;
		dfs(0, -1, 0);
		printf("%lld\n", (ns + MOD) % MOD);
	}
	return 0;
}
