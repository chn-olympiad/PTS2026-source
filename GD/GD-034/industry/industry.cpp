#include <bits/stdc++.h>
using namespace std;

constexpr int N = 1e5 + 5;

using ull = unsigned long long;

int cid, n, m;
array<vector<int>, N> G;

namespace Subtask1
{
	void solve()
	{
		int x = 1;
		for (int i = 1; i <= n; i++)
		{
			if (G[i].size() == n - 1)
			{
				x = i;
				break;
			}
		}
		cin >> m;
		while (m--)
		{
			int s, t, os, ot, r;
			cin >> s >> t >> os >> ot >> r;
			vector<int> cs, ct;
			if (os == 0) cs.emplace_back(s);
			else
			{
				if (s == t) cs.emplace_back(s);
				else if (s != x && t != x) cs.emplace_back(s), cs.emplace_back(x), cs.emplace_back(t);
				else 
				{
					cs.emplace_back((s != x ? s : t)), cs.emplace_back(x);
				}
			}
			if (ot == 0)
			{
				ct.emplace_back(t);
			}
			else
			{
				if (s == t) ct.emplace_back(s);
				else if (s != x && t != x) ct.emplace_back(s), ct.emplace_back(x), ct.emplace_back(t);
				else 
				{
					ct.emplace_back((s != x ? s : t)), ct.emplace_back(x);
				}
			}
			int ans = 0;
			for (auto &a : cs)
			{
				for (auto &b : ct)
				{
					if (a == x)
					{
						int rk = (b == x ? 1 : 2);
						ans += (rk <= r);
					}
					else
					{
						int rk = (b == a ? 1 : (b == x ? 2 : 3));
						ans += (rk <= r); 
					}
				}
			} 
			cout << ans << "\n";
		}
	}
}

namespace Subtask2
{
	array<array<int, 20>, N> faf;
	array<int, N> dep;
	void dfs(int u, int f)
	{
		faf[u][0] = f;
		dep[u] = dep[f] + 1;
		for (auto &j : G[u])
		{
			if (j ^ f)
			{
				dfs(j, u);
			}
		}
	}
	inline int LCA(int u, int v)
	{
		if (dep[u] < dep[v]) swap(u, v);
		int c = dep[u] - dep[v], k = 0;
		while (c)
		{
			if (c & 1) u = faf[u][k];
			c >>= 1, k++;
		}
		if (u == v) return u;
		for (int i = 19; i >= 0; i--)
		{
			if (faf[u][i] ^ faf[v][i]) u = faf[u][i], v = faf[v][i];
		}
		return faf[u][0];
	}
	void solve()
	{
		dfs(1, 0);
		for (int j = 1; j < 20; j++)
		{
			for (int i = 1; i <= n; i++) faf[i][j] = faf[faf[i][j - 1]][j - 1];
		}
		cin >> m;
		while (m--)
		{
			int s, t, os, ot, r;
			cin >> s >> t >> os >> ot >> r;
			if (os == 0 && ot == 0) cout << (s == t) << "\n";
			else if (os == 0 && ot == 1) cout << "1\n";
			else if (os == 1 && ot == 0) cout << "1\n";
			else
			{
				cout << dep[s] + dep[t] - 2 * dep[LCA(s, t)] + 1 << "\n";
			}
		}
	}
}

namespace Subtask3
{
	int rt;
	array<vector<int>, N> p;
	array<ull, N> hs;
	array<int, N> dfn, sz;
	int idx;
	ull xor_shift(ull x)
	{
		x ^= 817236717623;
		x ^= (x << 7);
		x ^= (x >> 13);
		x ^= (x << 17); 
		x ^= 817236717623;
		return x; 
	}
	inline bool cmp(int x, int y)
	{
		if (x == y) return 0;
		if (hs[x] == hs[y]) return 0;
		for (int i = 0; i < (int)min(p[x].size(), p[y].size()); i++)
		{
			if (hs[p[x][i]] == hs[p[y][i]]) continue;
			return cmp(p[x][i], p[y][i]);
		}
		return (p[x].size() > p[y].size());
	}
	void dfs(int u, int fa)
	{
		sz[u] = 1;
		dfn[u] = ++idx;
		hs[u] = 1;
		for (auto &j : G[u])
		{
			if (j == fa) continue;
			dfs(j, u);
			sz[u] += sz[j];
			p[u].emplace_back(j);
			hs[u] += xor_shift(hs[j]);
		}
		sort(p[u].begin(), p[u].end(), cmp); 
	}
	void solve()
	{
		cin >> m;
		while (m--)
		{
			int s, t, os, ot, r;
			cin >> s >> t >> os >> ot >> r;
			rt = s;
			for (int i = 1; i <= n; i++) vector<int>().swap(p[i]);
			idx = 0;
			dfs(s, 0);
			int c = 1;
			for (int i = 1; i <= n; i++) 
			{
				c += cmp(i, t);
				if (c > r) break;
			}
			cout << (c <= r) << "\n";
		}
	}
}

int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	ios::sync_with_stdio(0), cin.tie(0);
	cin >> cid >> n;
	for (int i = 1; i < n; i++)
	{
		int u, v;
		cin >> u >> v;
		G[u].emplace_back(v), G[v].emplace_back(u);
	}
	if (cid <= 1) Subtask1::solve();
	else if (cid == 2) Subtask2::solve();
	else if (cid >= 5 && cid <= 8) Subtask3::solve();
	return 0;
}
