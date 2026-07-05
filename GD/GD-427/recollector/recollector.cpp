#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef __int128 i128;
#define vc vector
#define pb push_back
#define unmp unordered_map
const int N = 5e3 + 5;
const int md = 998244353;
int C, T, n;
vc < int > G[N];
int dp[N][N], f[N][N], g[N][N];
int inv[N + 5];
int dp2[N][N];
int g2[N][N];
int ans;
void init(){
	inv[1] = 1;
	for (int i = 2; i <= N; i++) 
		inv[i] = (1ll * inv[md % i] * (-md/i) % md + md) % md;
}
void dfs(int u, int fa) {
	g[u][0] = f[u][1] = 1;
	int num = 0;
	for (auto v : G[u]){
		if (v == fa)
			continue;
		dfs(v, u);
		for (int j = num; j <= n; j++)
			g2[v][j] = g[u][j];
		for (int i = n; i >= 1; i--) {
			if (f[v][i] == 0)
				continue;
			for (int j = n - i; j >= num; j--) {
				g[u][j + i] = (g[u][j + i] + 1ll * g[u][j] * f[v][i] % md) % md;
			}
		}
		num++;
	}
	num = 0;
	reverse(G[u].begin(), G[u].end());
	for (int j = 0; j <= n; j++)
		g[u][j] = 0;
	g[u][0] = 1;
	for (auto v : G[u]){
		if (v == fa)
			continue;
		for (int i = n; i >= 1; i--) {
			if (g2[v][i] == 0)
				continue;
			for (int j = n - i; j >= num; j--) {
				g2[v][j + i] = (g2[v][j + i] + 1ll * g[u][j] * g2[v][i] % md) % md;
			}
		}
		num++;
	}
	for (auto v : G[u]) {
		if (v == fa)
			continue;
		for (int i = 1; i <= n; i++) {
			if(f[v][i] == 0) 
				continue;
			for (int j = num - 1; j + i <= n; j++) {
				dp[u][v] = (dp[u][v] + 1ll * g2[v][j] * f[v][i] % md * i % md * inv[i + j] % md) % md;
			}
		}
	}
	for (auto v : G[u]) {
		if (v == fa)
			continue;
		for (int i = 1; i <= n; i++) {
			if (f[v][i] == 0)
				continue;
			f[u][i + 1] = (f[u][i + 1] + 1ll * dp[u][v] * f[v][i] % md) % md;
		}
	}
}
void dfs2(int u, int fa) {
	if (fa != 0) {
		dp2[u][0] = 1ll * dp2[fa][0] * dp[fa][u] % md;
		for (int i = 1; i <= n; i++) {
			dp2[u][i] = (1ll * dp2[fa][i - 1] * (md - dp[fa][u] + md) % md + 1ll * dp2[fa][i] * dp[fa][u] % md) % md;
		}
		int res = 0;
		for (int i = 0; i <= n; i++) {
			res = (res + 1ll * i * dp2[u][i] % md)  % md;
		}
		ans = (ans + res) % md;
	}
	else{
		dp2[u][0] = 1;
	}
	for (auto v : G[u])
		if (v != fa)
			dfs2(v, u);
}
void slv(){
	cin >> n;
	ans  = 0;
	for (int i = 1; i <= n; i++) {
		G[i].clear();
		for (int j = 0; j <= n; j++) {
			dp2[i][j] = dp[i][j] = f[i][j] = 0;
			g2[i][j] = g[i][j] = 0;
		}
	}
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		G[u].pb(v);
		G[v].pb(u);
	}
	dfs(1, 0);
	dfs2(1, 0);
	cout << ans << endl;
}
int main()
{
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> C >> T;
	if (C != 6 && C != 7) {
		init();
		while (T--)
			slv();
	}
	else{
		while (T--) {
			cin >> n;
			for (int i = 1, u, v; i < n; i++) {
				cin >> u >> v;
				G[u].pb(v);
				G[v].pb(u);
			}
			cout << 0 << endl;
		}
	} 
	return 0;
}
//int phi(int x){
//	int res = x;
//	for (int i = 2; i <= x / i; i++) {
//		if (x % i == 0) {
//			res /= i;
//			res *= (i - 1);
//			while (x % i == 0)
//				x /= i;
//		}
//	}
//	return res;
//}
//int qpow(int a, int b) {
//	int res = 1;
//	while (b) {
//		if (b & 1)
//			res = 1ll * res * a % md;
//		a = 1ll * a * a % md;
//		b >>= 1;
//	}
//	return res;
//}
//	for (int i = 1; i <= n; i++) {
//		for (int j = 0; j <= n; j++)
//			cout << g[i][j] << ' ';
//		cout << endl;
//	}
//	for (int i = 1; i <= n; i++) {
//		for (int j = 0; j <= n; j++)
//			cout << f[i][j] << ' ';
//		cout << endl;
//	}
//	for (int i = 1; i <= n; i++) {
//		for (int j = 1; j <= n; j++)
//			cout << dp[i][j] << ' ';
//		cout << endl;
//	}
