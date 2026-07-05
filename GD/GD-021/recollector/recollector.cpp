#include <bits/stdc++.h>
using namespace std;
#define int long long
//int st;
const int maxn = 5005, mod = 998244353;
int inv[maxn];
int n;
vector<int> e[maxn];
vector<int> son[maxn];
int MOD(int x) {
	return (x >= mod ? x - mod : x);
}
int ans[maxn];
int dp[maxn][maxn], sz[maxn], len[maxn], mxd[maxn], nw, t[maxn][maxn], res[maxn];
void clr() {
	for (int i = 1; i <= n; i++)
		e[i].clear(), ans[i] = 0, son[i].clear(), mxd[i] = 0, res[i] = 0;
	for (int i = 1; i <= n; i++)
		for (int j = 0; j <= n; j++)
			dp[i][j] = 0, t[i][j] = 0;
	inv[0] = inv[1] = 1;
	for (int i = 2; i <= n; i++)
		inv[i] = (mod - mod / i) * inv[mod % i] % mod;
}
void solve(int u, int l, int r) {
	if(l == r) {
		int v = son[u][l];
		for (int i = 0; i <= len[nw]; i++)
			for (int x = 1; x <= mxd[v]; x++) {
				int val = t[nw][i] * dp[v][x] % mod * x % mod * inv[i + x] % mod;
				dp[u][x + 1] = MOD(dp[u][x + 1] + val);
				ans[v] = MOD(ans[v] + val);
			}
		return ;
	}
	int mid = l + r >> 1;
	for (int i = mid + 1; i <= r; i++) {
		int v = son[u][i];
		for (int j = 0; j <= len[nw]; j++)
			for (int k = 1; k <= mxd[v]; k++)
				t[nw + 1][j + k] = MOD(t[nw + 1][j + k] + t[nw][j] * dp[v][k] % mod);
		nw++, len[nw] = len[nw - 1] + mxd[v];
	}
	solve(u, l, mid);
	for (int i = r; i >= mid + 1; i--) {
		for (int j = 0; j <= len[nw]; j++)
			t[nw][j] = 0;
		len[nw] = 0; nw--;
	}
	for (int i = l; i <= mid; i++) {
		int v = son[u][i];
		for (int j = 0; j <= len[nw]; j++)
			for (int k = 1; k <= mxd[v]; k++)
				t[nw + 1][j + k] = MOD(t[nw + 1][j + k] + t[nw][j] * dp[v][k] % mod);
		nw++, len[nw] = len[nw - 1] + mxd[v];
	}
	solve(u, mid + 1, r);
	for (int i = mid; i >= l; i--) {
		for (int j = 0; j <= len[nw]; j++)
			t[nw][j] = 0;
		len[nw] = 0; nw--;
	}
}
void dfs(int u, int fa) {
	mxd[u] = 1;
	for (int i = 0; i < e[u].size(); i++) {
		int v = e[u][i];
		if(v == fa)
			continue;
		dfs(v, u);
		son[u].push_back(v);
		mxd[u] = max(mxd[u], mxd[v] + 1);
	}
	nw = 0;
	t[0][0] = 1; len[0] = 0;
	if(son[u].size())
		solve(u, 0, son[u].size() - 1);
	else
		dp[u][1] = 1;
//	cout << u << "debug" << " " << mxd[u] << endl;
//	for (int i = 1; i <= mxd[u]; i++)
//		cout << dp[u][i] << " ";
//	cout << endl;
}
int all;
void redfs(int u, int fa) {
	all = MOD(all + res[u]);
//	cout << u << "adfasdf" << res[u] << endl;
	for (int i = 0; i < e[u].size(); i++) {
		int v = e[u][i];
		if(v == fa)
			continue;
		res[v] = (res[u] + mod + 1 - ans[v]) % mod;
		redfs(v, u);
	}
}
//int ed;
void solve() {
	cin >> n;
	clr();
	all = 0;
	for (int i = 1; i < n; i++) {
		int x, y; cin >> x >> y;
		e[x].push_back(y);
		e[y].push_back(x);
	}
	dfs(1, 0);
	redfs(1, 0);
	cout << all << endl;
}
signed main() {
//	cerr << (&ed - &st) / 1024 / 1024 * 8 << endl;
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int T; cin >> T; cin >> T;
	while(T--)
		solve();	
	return 0;
} 
