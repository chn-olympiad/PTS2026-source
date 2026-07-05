#include<bits/stdc++.h>
#define int long long
using namespace std;
constexpr int MAXN = 5009, MOD = 998244353;
int c, t;
int qpow(int a, int b) {
	int rt = 1;
	while(b) {
		if(b & 1) rt = (rt * a) % MOD;
		a = (a * a) % MOD;
		b >>= 1;
	}
	return rt;
}
int n, u, v, ans, l[MAXN], s[MAXN], mx[MAXN], mx2[MAXN], f[MAXN][MAXN], g[MAXN][MAXN];
vector<int> G[MAXN];
void init() {
	for(int i = 1; i <= n; i++) {
		G[i].clear();
		for(int j = 1; j <= mx[i]; j++) f[i][j] = 0;
		mx[i] = 0;
		for(int j = 1; j <= mx2[i]; j++) g[i][j] = 0;
		mx2[i] = 0;
		l[i] = s[i] = 0;
	}
	n = u = v = ans = 0;
}
void dfs1(int u, int fa) { // l, s, mx, f
	if(G[u].size() == 1 && u != 1) {
		f[u][1] = 1;
		l[u] = 1, s[u] = 1, mx[u] = 1;
		return;
	}
	for(auto v : G[u]) {
		if(v == fa) continue;
		dfs1(v, u);
		s[u] = (s[u] + l[v]) % MOD;
		mx[u] = max(mx[u], mx[v] + 1); 
	}
	for(auto v : G[u]) {
		if(v == fa) continue;
		for(int x = 1; x <= mx[v]; x++) f[u][x + 1] = (f[u][x + 1] + ((((f[v][x] * x) % MOD) * qpow(s[u], MOD - 2)) % MOD))% MOD;
	}
	for(int x = 1; x <= mx[u]; x++) l[u] = (l[u] + ((x * f[u][x]) % MOD) % MOD) % MOD;
}
void dfs2(int u, int fa) {
	for(auto v : G[u]) {
		if(v == fa) continue;
		if((G[u].size() == 1 && u == 1) || (G[u].size() == 2 && u != 1)) {
			mx2[v] = mx2[u];
			for(int x = 1; x <= mx2[u]; x++) g[v][x] = g[u][x];
		}
		else {
			mx2[v] = mx2[u] + 1;
			for(int x = 1; x <= mx2[u]; x++) {
				g[v][x] = (g[v][x] + (g[u][x] * (l[v] * qpow(s[u], MOD - 2) % MOD) % MOD) % MOD) % MOD;
				g[v][x + 1] = (g[v][x + 1] + (((g[u][x] * ((s[u] - l[v] + MOD) % MOD) % MOD) % MOD) * qpow(s[u], MOD - 2) % MOD) % MOD) % MOD;
			}
		}
		dfs2(v, u);
	}
}
int solve0() {
	dfs1(1, 0);
	g[1][1] = 1;
	mx2[1] = 1;
	dfs2(1, 0);
	for(int u = 1; u <= n; u++) for(int x = 1; x <= mx2[u]; x++) ans = (ans + ((x - 1) * g[u][x]) % MOD) % MOD;
//	for(int u = 1; u <= n; u++) for(int x = 1; x <= mx2[u]; x++) ans = (ans + g[u][x]) % MOD;
	// debug
//	cout << "\ndebug:\n";
//	cout << "l s\n";
//	for(int i = 1; i <= n; i++) cout << l[i] << ' ' << s[i] << '\n';
//	cout << "\nf\n";
//	for(int u = 1; u <= n; u++) {
//		for(int x = 1; x <= mx[u]; x++) cout << f[u][x] << ' ';
//		cout << '\n';
//	}
//	cout << "\ng\n";
//	for(int u = 1; u <= n; u++) {
//		for(int x = 1; x <= mx2[u]; x++) cout << g[u][x] << ' ';
//		cout << '\n';
//	}
//	cout << cal_f(2, 3) << '\n';
//	cout << f[1][3] << '\n';
//	cout << "end debug\n\n";
	return ans;
}
int solve3() {return 0;} // subtask 6, 7
int solve8() {return 0;} // n = 1
void solve() {
	init();
	scanf("%lld", &n);
	for(int i = 1; i < n; i++) {
		scanf("%lld %lld", &u, &v);
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(n == 1) printf("%lld\n", solve8());
	else if(c == 6 || c == 7) printf("%lld\n", solve3());
	else printf("%lld\n", solve0());
}
signed main() {
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%lld %lld", &c, &t);
	while(t--) solve();
	return 0;
}

/*
recollector
*/
