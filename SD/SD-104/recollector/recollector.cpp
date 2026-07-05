#include <bits/stdc++.h>
using namespace std;

const int maxn = 5e3;
const int mod = 998244353;

int qpow(int x , int a) {
	int res = 1;
	while (a) {
		if (a & 1) res = 1ll * res * x % mod;
		a >>= 1;
		x = 1ll * x * x % mod;
	}
	return res;
}

int inv[maxn + 5];

inline void init() {
	for (int i = 0; i <= maxn; i++)
		inv[i] = qpow(i , mod - 2);
}

int n , fa[maxn + 5];
vector<int> edge[maxn + 5];
int mx[maxn + 5] , P[maxn + 5] , dp[maxn + 5][maxn + 5]; 
int pre[maxn + 5][maxn + 5] , suf[maxn + 5][maxn + 5] , f[maxn + 5];

inline void dfs_1(int u) {
	mx[u] = 1;
	if ((int) edge[u].size() == 1 && u != 1) {
		dp[u][1] = 1;
		return ;
	}
	for (auto v : edge[u])
		if (v != fa[u]) {
			P[v] = 0;
			fa[v] = u;
			dfs_1(v);
			mx[u] = max(mx[u] , mx[v] + 1); 
		}
	int s = 0 , m = (int) edge[u].size();
	for (int i = 0; i <= m + 1; i++)
		for (int j = 0; j <= n; j++)
			pre[i][j] = suf[i][j] = 0;
	pre[0][0] = suf[m + 1][0] = 1;
	for (int k = 1; k <= m; k++) {
		int v = edge[u][k - 1];
		for (int i = 0; i <= s + mx[v]; i++)
			pre[k][i] = 0;
		if (v != fa[u]) {
			for (int i = 0; i <= s; i++) 
				for (int j = 1; j <= mx[v]; j++)
					pre[k][i + j] = (pre[k][i + j] + 1ll * pre[k - 1][i] * dp[v][j] % mod) % mod;
			s += mx[v];
		} else 
			for (int i = 0; i <= s; i++)
				pre[k][i] = pre[k - 1][i];
	}
	s = 0;
	for (int k = m; k >= 1; k--) {
		int v = edge[u][k - 1];
		for (int i = 0; i <= s + mx[v]; i++)
			suf[k][i] = 0;
		if (v != fa[u]) {
			for (int i = 0; i <= s; i++)
				for (int j = 1; j <= mx[v]; j++)
					suf[k][i + j] = (suf[k][i + j] + 1ll * suf[k + 1][i] * dp[v][j] % mod) % mod;
			s += mx[v];
		} else 
			for (int i = 0; i <= s; i++)
				suf[k][i] = suf[k + 1][i];
	}
	for (int k = 1 , c = 0; k <= m; k++) {
		int v = edge[u][k - 1];
		for (int i = 0; i <= s; i++)
			f[i] = 0;
		for (int len = 0; len <= s - mx[v]; len++) 
			for (int l1 = 0; l1 <= min(len , c); l1++) {
				f[len] = (f[len] + 1ll * pre[k - 1][l1] * suf[k + 1][len - l1] % mod) % mod;
			}
		if (v != fa[u]) {
			for (int l1 = 1; l1 <= mx[v]; l1++) 
				for (int len = 0; len <= s - l1; len++) {
					P[v] = (P[v] + 1ll * f[len] * dp[v][l1] % mod * l1 % mod * inv[len + l1] % mod) % mod;
					dp[u][l1 + 1] = (dp[u][l1 + 1] + 1ll * f[len] * dp[v][l1] % mod * l1 % mod * inv[len + l1] % mod) % mod;
			}
			c += mx[v];
		}
	}
}

int E[maxn + 5];

inline void dfs_2(int u) {
	int sum = 0;
	for (auto v : edge[u])
		if (v != fa[u])
			sum = (sum + P[v]) % mod;
	for (auto v : edge[u])
		if (v != fa[u]) {
			E[v] = (E[u] + (sum - P[v] + mod) % mod) % mod;
			dfs_2(v);
		}
}

inline void solve() {
	scanf ("%d" , &n);
	for (int i = 1; i <= n; i++)
		edge[i].clear();
	memset(dp , 0 , sizeof(dp));
	for (int i = 1; i < n; i++) {
		int u , v;
		scanf ("%d%d" , &u , &v);
		edge[u].push_back(v);
		edge[v].push_back(u);
 }
	dfs_1(1);
	dfs_2(1);
	int ans = 0;
	for (int i = 1; i <= n; i++)
		ans = (ans + E[i]) % mod;
	printf ("%d\n" , ans);
}

int main() {
	freopen("recollector.in" , "r" , stdin);
	freopen("recollector.out" , "w" , stdout);
	init();
	int c , t;
	scanf ("%d%d" , &c , &t);
	while (t--) solve();
}

