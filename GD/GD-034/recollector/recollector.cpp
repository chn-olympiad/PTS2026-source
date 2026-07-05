#include <bits/stdc++.h>
using namespace std;

constexpr int N = 5005, MOD = 998244353;

int cid, t, n;

array<int, N> sd, val, sz, faf, son;
array<vector<int>, N> G;
array<array<int, N>, N> f;
array<int, N> g, inv, h, vv, tmp;

inline int qpow(int a, int b)
{
	int res = 1, base = a;
	while (b)
	{
		if (b & 1) res = 1ll * res * base % MOD;
		base = 1ll * base * base % MOD;
		b >>= 1;
	}
	return res;
}

inline void dfs1(int u, int fa)
{
	faf[u] = fa;
	sz[u] = 1;
	sd[u] = 1;
	for (auto &j : G[u])
	{
		if (j == fa) continue;
		dfs1(j, u);
		sz[u] += sz[j];
		sd[u] = max(sd[u], sd[j] + 1);
		if (sz[son[u]] < sz[j]) son[u] = j;
	}
}

inline void dfs2(int u)
{
	int c = 0;
	for (auto &j : G[u])
	{
		if (j == faf[u]) continue;
		dfs2(j), c++;
	}
	if (!c)
	{
		f[u][1] = 1;
		return;
	}
	for (auto &j : G[u])
	{
		if (j != son[u]) continue;
		for (int x = 0; x <= sz[u] - sz[j]; x++) g[x] = 0;
		g[0] = 1;
		int now = 0;
		for (auto &k : G[u])
		{
			if (k == faf[u] || k == j) continue;
			for (int x = 0; x <= now + sd[k]; x++) h[x] = 0;
			for (int x = now; x >= 0; x--)
			{
				for (int y = 1; y <= sd[k]; y++)
				{
					h[x + y] += 1ll * g[x] * f[k][y] % MOD;
					h[x + y] >= MOD ? h[x + y] -= MOD : 0;
				}
			}
			now += sd[k];
			for (int x = 0; x <= now; x++) g[x] = h[x];
		}
		for (int x = 1; x <= sd[j]; x++)
		{
			int s = 0;
			for (int tots = 0; tots <= now; tots++)
			{
				s += 1ll * g[tots] * x % MOD * inv[tots + x] % MOD;
				s >= MOD ? s -= MOD : 0;
			}
			s = 1ll * s * f[j][x] % MOD;
			f[u][x + 1] += s, f[u][x + 1] >= MOD ? f[u][x + 1] -= MOD : 0;
			val[j] += s, val[j] >= MOD ? val[j] -= MOD : 0;
		}
	}
	// calc
	for (int x = 0; x <= sz[u]; x++) g[x] = 0;
	g[0] = 1;
	int now = 0;
	for (auto &k : G[u])
	{
		if (k == faf[u]) continue;
		for (int x = 0; x <= now + sd[k]; x++) h[x] = 0;
		for (int x = now; x >= 0; x--)
		{
			for (int y = 1; y <= sd[k]; y++)
			{
				h[x + y] += 1ll * g[x] * f[k][y] % MOD;
				h[x + y] >= MOD ? h[x + y] -= MOD : 0;
			}
		}
		now += sd[k];
		for (int x = 0; x <= now; x++) g[x] = h[x];
	}
	for (auto &k : G[u])
	{
		if (k == faf[u] || k == son[u]) continue;
		for (int x = 0; x <= now; x++)
		{
			tmp[x] = g[x];
			h[x] = 0;
		}
		// sigma i=1^now g[i]x^i / sigma j=1^sd[k] f[k][j]x^j
		int pos = -1;
		for (int x = sd[k]; x >= 1; x--)
		{
			if (f[k][x])
			{
				pos = x;
				break;
			}
		}
		if (pos != -1)
		{
			int iv = qpow(f[k][pos], MOD - 2); 
			for (int x = now; x >= pos; x--)
			{
				if (!tmp[x]) continue;
				int dc = 1ll * tmp[x] * iv % MOD;
				h[x - pos] = dc;
				int now = pos;
				for (int y = x; y >= x - pos + 1 && y >= 1; y--)
				{
					tmp[y] -= 1ll * f[k][now] * dc % MOD;
					tmp[y] < 0 ? tmp[y] += MOD : 0;
					now--;
				}
			}
		}
		else
		{
			for (int x = 1; x <= now - sd[k]; x++) h[x] = g[x];
		}
		for (int x = 1; x <= sd[k]; x++)
		{
			int s = 0;
			for (int tots = 0; tots <= now; tots++)
			{
				s += 1ll * h[tots] * x % MOD * inv[tots + x] % MOD;
				s >= MOD ? s -= MOD : 0;
			}
			s = 1ll * s * f[k][x] % MOD;
			f[u][x + 1] += s, f[u][x + 1] >= MOD ? f[u][x + 1] -= MOD : 0;
			val[k] += s, val[k] >= MOD ? val[k] -= MOD : 0;
		}
	}
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	for (int i = 0; i < N; i++) inv[i] = qpow(i, MOD - 2);
	cin >> cid >> t;
	while (t--)
	{
		cin >> n;
		for (int i = 1; i <= n; i++)
		{
			f[i].fill(0);
			sd[i] = val[i] = sz[i] = son[i] = faf[i] = 0;
			vector<int>().swap(G[i]);
 		}
 		for (int i = 1; i < n; i++)
 		{
 			int u, v;
 			cin >> u >> v;
 			G[u].emplace_back(v), G[v].emplace_back(u);
		}
		dfs1(1, 0);
		dfs2(1);
		int ans = 0;
		for (int i = 2; i <= n; i++)
		{
			//cerr << "??: " << i << " " << val[i] << "\n";
			val[i] = 1 - val[i];
			val[i] < 0 ? val[i] += MOD : 0;
			ans += 1ll * val[i] * sz[i] % MOD;
			ans >= MOD ? ans -= MOD : 0;
		}
		cout << ans << "\n";
	}
	return 0;
} 
