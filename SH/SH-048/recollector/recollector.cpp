#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ll;
const int N = 5009;
const ll mod = 998244353;
template <typename _Tp1, typename _Tp2> inline void adt(_Tp1&x, const _Tp2&y) {(x += y) >= mod && (x -= mod);}
int n,u,v,sz[N],h[N];
vector<int> to[N];
ll p[N][N],pre[N][N],suf[N][N],ans,inv[N<<1];
void init(int n)
{
	inv[1] = 1;
	for (int i = 2; i <= n; ++i) inv[i] = (mod - inv[mod % i]) * (mod / i) % mod;
}
void dfs(int u, int fa)
{
	sz[u] = 1;
	h[u] = 1;
	int idfa = 0;
	for (int i = 0; i < to[u].size(); ++i)
	{
		int v = to[u][i];
		if (v == fa) idfa = i; else
		{
			dfs(v, u);
			sz[u] += sz[v];
			h[u] = max(h[u], h[v] + 1);
		}
	}
	if (fa)
	{
		swap(to[u][idfa], to[u][to[u].size() - 1]);
		to[u].erase(to[u].end() - 1, to[u].end());
	}
	if (to[u].empty()) return void(p[u][1] = 1);
	for (int j = 0; j <= n; ++j) pre[0][j] = p[to[u][0]][j];
	for (int i = 1; i < to[u].size(); ++i) for (int j = 0; j <= n; ++j)
	{
		int v = to[u][i];
		pre[i][j] = 0;
		for (int k = 0; k <= j && k <= h[v]; ++k) adt(pre[i][j], pre[i - 1][j - k] * p[v][k] % mod);
	}
	for (int j = 1; j <= n; ++j) suf[to[u].size()][j] = 0;
	suf[to[u].size()][0] = 1;
	for (int i = to[u].size() - 1; i >= 0; --i) for (int j = 0; j <= n; ++j)
	{
		int v = to[u][i];
		suf[i][j] = 0;
		for (int k = 0; k <= j && k <= h[v]; ++k) adt(suf[i][j], suf[i + 1][j - k] * p[v][k] % mod);
	}
	int v = to[u][0];
	for (int j = 0; j <= n; ++j) for (int k = 0; k <= h[v]; ++k)
	{
		ll t = suf[1][j] * p[v][k] % mod * inv[j + k] % mod * k % mod;
		if (!t) continue;
		adt(ans, mod - sz[v] * t % mod);
		adt(p[u][k + 1], t);
	}
	for (int i = 1; i < to[u].size(); ++i) for (int j = 0; j <= n; ++j)
	{
		v = to[u][i];
		ll tmp = 0;
		for (int k = 0; k <= j; ++k) adt(tmp, pre[i - 1][k] * suf[i + 1][j - k] % mod);
		for (int k = 0; k <= h[v]; ++k)
		{
			ll t = tmp * p[v][k] % mod * inv[j + k] % mod * k % mod;
			if (!t) continue;
			adt(ans, mod - sz[v] * t % mod);
			adt(p[u][k + 1], t);
		}
	}
	for (auto v : to[u]) adt(ans, sz[v]);
}
void mian()
{
	for (int u = 1; u <= n; ++u) to[u].clear();
	for (int u = 1; u <= n; ++u) for (int l = 0; l <= h[u]; ++l) p[u][l] = 0;
	scanf("%d", &n);
	init(2 * n);
	for (int i = 1; i < n; ++i)
	{
		scanf("%d%d", &u, &v);
		to[u].push_back(v);
		to[v].push_back(u);
	}
	ans = 0;
	dfs(1, 0);
	printf("%llu\n", ans);
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	int t;
	scanf("%*d%d", &t);
	while (t--) mian();
	return 0;
}