#include<iostream>
#include<cstdio>
#include<cstring>
#include<algorithm>
#include<vector>
#include<queue>
using namespace std;
#define int long long
inline int read() {
	int a = 0, b = 1; char c = getchar();
	while(c < '0' || c > '9') b = ((c == '-') ? (-b) : b), c = getchar();
	while(c >= '0' && c <= '9') a = (a << 3) + (a << 1) + (c - '0'), c = getchar();
	return a * b;
}
const int mod = 998244353;
const int N = 510;
inline int qpow(int a, int b) {
	int ans = 1;
	while(b) {
		if(b & 1) ans = (ans * a) % mod;
		b >>= 1; a = (a * a) % mod;
	}
	return ans;
}
int C, T, n, mxd[5010], siz[5010], P[N][N], E[N][N], tmp[N], inv[10010];
vector<int> e[1000010];
void DFS(int u, int fa, int I) {
	if(I >= e[u].size()) {
		int xxx = 1, sum = 0, sume = 0, sumsz = 0;
		for(int i = 0, v; i < e[u].size(); i++) {
			v = e[u][i];
			if(v == fa) continue;
			xxx = (xxx * P[v][tmp[i]]) % mod; sum += tmp[i], sume += E[v][tmp[i]], sumsz += siz[v];
		}
		sume %= mod;
		for(int i = 0, v; i < e[u].size(); i++) {
			v = e[u][i];
			if(v == fa) continue;
			P[u][tmp[i] + 1] = (P[u][tmp[i] + 1] + (tmp[i] * inv[sum] % mod) * xxx) % mod;
		}
		for(int i = 0, v; i < e[u].size(); i++) {
			v = e[u][i];
			if(v == fa) continue;
			E[u][tmp[i] + 1] = (E[u][tmp[i] + 1] + ((tmp[i] * inv[sum] % mod) * xxx % mod) * ((sume + sumsz - siz[v]) % mod)) % mod;
		}
		
		return;
	}
	if(e[u][I] == fa) {DFS(u, fa, I + 1); return;}
	for(int i = 1; i <= mxd[e[u][I]]; i++) {
		tmp[I] = i;
		DFS(u, fa, I + 1);
	}
}
void dfs(int u, int fa) {
	mxd[u] = 0, siz[u] = 1; int cnt = 0;
	for(int i = 0, v; i < e[u].size(); i++) {
		v = e[u][i];
		if(v != fa) {
			dfs(v, u); cnt++;
			mxd[u] = max(mxd[u], mxd[v]);
			siz[u] += siz[v];
		}
	}
	mxd[u]++;
	if(cnt == 0) {
		P[u][1] = 1, E[u][1] = 0;
		return;
	}
	DFS(u, fa, 0); 
	for(int i = 1; i <= mxd[u]; i++) E[u][i] = E[u][i] * qpow(P[u][i], mod - 2) % mod;
	
}
void solve() {
	n = read();
	for(int i = 1, u, v; i < n; i++) {
		u = read(), v = read();
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(1, 0);
	int ans = 0;
	for(int i = 1; i <= mxd[1]; i++) ans = (ans + E[1][i] * P[1][i]) % mod;
	printf("%lld\n", ans);
	for(int i = 0; i <= n; i++) {
		for(int j = 0; j <= n; j++) {
			P[i][j] = E[i][j] = 0;
		}
		e[i].clear();
	} 
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	for(int i = 1; i <= 10000; i++) inv[i] = qpow(i, mod - 2);
	C = read(), T = read();
	while(T--) {
		solve();
	}
	return 0;
}
