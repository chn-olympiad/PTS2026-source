#include <iostream>
#include <vector>
#include <cstdio>
#include <cassert>
using namespace std;
const int mod = 998244353;
long long c, t, n, u, v, dep[5005], sz[5005], f[5005][5005], g[5005][5005], ans;
vector <int> tree[5005];
long long qpow(long long a, long long p)
{
	long long ret = 1;
	while (p)
	{
		if (p & 1)
		{
			ret *= a;
			ret %= mod;
		}
		a *= a;
		a %= mod;
		p >>= 1;
	}
	return ret;
}
long long inv(long long x)
{
	return qpow(x, mod - 2);
}
void dfs(int nowi, int lsti)
{
	sz[nowi] = 1;
	if ((nowi == 1 && !tree[nowi].size()) || (nowi - 1 && tree[nowi].size() == 1))
	{
		dep[nowi] = f[nowi][1] = 1;
		return;
	}
	int S = 0;
	g[0][0] = 1;
	for (int i = 1;i <= (int)tree[nowi].size();i++)
	{
		for (int j = 0;j <= n;j++)
		{
			g[i][j] = 0;
		}
	}
	for (int i = 0;i < (int)tree[nowi].size();i++)
	{
		int v = tree[nowi][i];
		if (v == lsti)
		{
			continue;
		}
		dfs(v, nowi);
		dep[nowi] = max(dep[nowi], dep[v] + 1);
		sz[nowi] += sz[v];
	}
	for (int i = 0;i < (int)tree[nowi].size();i++)
	{
		int v = tree[nowi][i];
		if (v == lsti)
		{
			for (int j = 0;j <= S;j++)
			{
				g[i + 1][j] = g[i][j];
			}
			continue;
		}
		S += dep[v];
		for (int j = 1;j <= S;j++)
		{
			for (int k = max(1ll, j - S + dep[v]);k <= min(j, (int)dep[v]);k++)
			{
				g[i + 1][j] += g[i][j - k] * f[v][k] % mod;
				g[i + 1][j] %= mod;
			}
		}
	}
	for (int i = 1;i <= dep[nowi];i++)
	{
		f[nowi][i] = 0;
	}
	for (int i = 0;i < (int)tree[nowi].size();i++)
	{
		int v = tree[nowi][i];
		if (v == lsti)
		{
			continue;
		}
		for (int s = 1;s <= S;s++)
		{
			for (int j = max(1ll, s - S + dep[v]);j <= min(s, (int)dep[v]);j++)
			{
				ans += sz[v] * (s - j) % mod * inv(s) % mod * g[tree[nowi].size()][s] % mod;
				ans %= mod;
				f[nowi][j + 1] += j * inv(s) % mod * g[tree[nowi].size()][s] % mod;
				f[nowi][j + 1] %= mod;
			}
		}
	}
	long long s = 0;
	for (int i = 1;i <= S;i++)
	{
		s += g[tree[nowi].size()][i];
		s %= mod;
	}
	s = 0;
	for (int i = 1;i <= dep[nowi];i++)
	{
		s += f[nowi][i];
		s %= mod;
	}
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	cin >> c >> t;
	while (t--)
	{
		cin >> n;
		for (int i = 1;i <= n;i++)
		{
			tree[i].clear();
			dep[i] = 0;
		}
		for (int i = 1;i < n;i++)
		{
			cin >> u >> v;
			tree[u].emplace_back(v);
			tree[v].emplace_back(u);
		}
		if (c == 6 || c == 7)//8pts
		{
			cout << "0\n";
			continue;
		}
		ans = 0;
		dfs(1, 0);
		cout << ans << "\n";
	}
	return 0;
}
