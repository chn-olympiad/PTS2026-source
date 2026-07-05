#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod = 998244353;
const int N = 5e3 + 10;
ll dp[N][N], pre[N][N], suf[N][N], cal[N][N], inv[N]; // set (i, 0) for the limit of the repeats
int sz[N], dep[N];
inline ll fp(ll a, ll b)
{
	ll ret = 1;
	while (b)
	{
		if (b & 1) ret = ret * a % mod;
		a = a * a % mod, b >>= 1;
	}
	return ret;
}
vector<int> g[N];
int bef[N], aft[N];
ll ans;
inline void calc(int x, int fa)
{
	dep[x] = dep[fa] + 1, sz[x] = 1;
	int lst = 0;
	for (int y : g[x])
	{
		if (y == fa) continue;
		calc(y, x), sz[x] += sz[y];
		// merge lst & x
		bef[y] = lst, lst = y, pre[y][5001] = pre[bef[y]][5001] + dp[y][5001];
		for (int j = 0; j <= pre[bef[y]][5001]; j++)
			for (int k = 1; k <= dp[y][5001]; k++)
				pre[y][j + k] = (pre[y][j + k] + pre[bef[y]][j] * dp[y][k]) % mod;
	}
	lst = 0;
	for (int i = g[x].size() - 1; i >= 0; i--)
	{
		int y = g[x][i];
		if (y == fa) continue;
		aft[y] = lst, lst = y, suf[y][5001] = suf[aft[y]][5001] + dp[y][5001];
		for (int j = 0; j <= suf[aft[y]][5001]; j++)
			for (int k = 1; k <= dp[y][5001]; k++)
				suf[y][j + k] = (suf[y][j + k] + suf[aft[y]][j] * dp[y][k]) % mod;
	}
	ll maxn = 0;
	for (int y : g[x])
	{
		if (y == fa) continue;
		// calc the ans of every edge
		ll p = 0;
		cal[y][5001] = pre[bef[y]][5001] + suf[aft[y]][5001];
		for (int j = 0; j <= pre[bef[y]][5001]; j++)	
			for (int k = 0; k <= suf[aft[y]][5001]; k++)
				cal[y][j + k] = (cal[y][j + k] + pre[bef[y]][j] * suf[aft[y]][k]) % mod;
		for (int j = 0; j <= cal[y][5001]; j++)
			for (int k = 1; k <= dp[y][5001]; k++)
			{
				ll temp = cal[y][j] * dp[y][k] % mod * k % mod * inv[j + k];
				p = (p + temp) % mod, dp[x][k + 1] = (dp[x][k + 1] + temp) % mod;
			}
		ans = (ans + (mod + 1 - p) * sz[y]) % mod, maxn = max(maxn, dp[y][5001]);
	}
	if (!lst) // leaf dots
		dp[x][1] = dp[x][5001] = 1;
	else dp[x][5001] = maxn + 1;
}
inline void solve()
{
	int n;
	cin >> n, ans = 0, pre[0][0] = suf[0][0] = 1;
	for (int i = 1; i <= n; i++) 
	{
		if (!inv[i]) inv[i] = fp(i, mod - 2) % mod;
		g[i].clear(), sz[i] = dep[i] = 0;
	}
	for (int i = 1; i <= n; i++) 
	{
		for (int j = 0; j <= n; j++) dp[i][j] = pre[i][j] = suf[i][j] = cal[i][j] = 0;
		dp[i][5001] = pre[i][5001] = suf[i][5001] = cal[i][5001] = 0;
	}
	for (int i = 1; i < n; i++)
	{
		int u, v;
		cin >> u >> v, g[u].emplace_back(v), g[v].emplace_back(u);
	}
	calc(1, 0), cout << ans << "\n";
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c, T;
	cin >> c >> T;
	while (T--) solve();
	return 0;
}
