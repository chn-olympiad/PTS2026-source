#ifndef DEBUG
#define NDEBUG
#endif

#include <bits/stdc++.h>
using namespace std;

const unsigned MOD = 998244353;

struct modint
{
	unsigned nm;
	modint() { }
	modint(unsigned x) : nm(x) { assert(x < MOD); }
	modint(int x) : nm(x) { assert(0 <= x && x < (int)MOD); }
};

namespace
{
	modint& operator+=(modint& x, modint y)
	{
		x.nm += y.nm;
		if(x.nm >= MOD)
			x.nm -= MOD;
		return x;
	}
	modint operator+(modint x, modint y)
	{ return x += y; }
	modint& operator-=(modint& x, modint y)
	{
		if(x.nm < y.nm)
			x.nm += MOD;
		x.nm -= y.nm;
		return x;
	}
	modint operator-(modint x, modint y)
	{ return x -= y; }
	modint operator*(modint x, modint y)
	{ return (unsigned)(1ull * x.nm * y.nm % MOD); }
	modint& operator*=(modint& x, modint y)
	{ return x = x * y; }
}

modint quick_pow(modint x, int y)
{
	modint res = 1;
	while(y)
	{
		if(y & 1)
			res *= x;
		x *= x;
		y >>= 1;
	}
	return res;
}

const int N = 5e3 + 8;
int n;
vector<int> edge[N];
int siz[N], hig[N];
modint inv[N];
modint f[N][N];
modint pre[N][N], suf[N][N];
modint h[N];
int premx[N], sufmx[N];
modint ans;

void add(int u, int v)
{ edge[u].push_back(v); }

void dfs1(int u, int fa)
{
	hig[u] = 1;
	siz[u] = 1;
	for(int v : edge[u])
	{
		if(v == fa)
			continue;
		dfs1(v, u);
		siz[u] += siz[v];
		hig[u] = max(hig[u], hig[v] + 1);
	}
	for(auto it = edge[u].begin(); it != edge[u].end(); ++it)
		if(*it == fa)
		{
			edge[u].erase(it);
			break;
		}
}

void dfs2(int u)
{
	if(edge[u].empty())
	{
		f[u][1] = 1;
		return;
	}
	for(int v : edge[u])
		dfs2(v);
	const int m = (int)edge[u].size();
	if(m == 1)
	{
		memcpy(f[u] + 1, f[edge[u][0]], sizeof(int) * (hig[edge[u][0]] + 2));
		return;
	}
	premx[0] = hig[edge[u][0]];
	memcpy(pre[0], f[edge[u][0]], sizeof(int) * (premx[0] + 2));
	for(int i = 1; i < m - 1; i++)
	{
		const int v = edge[u][i];
		premx[i] = premx[i - 1] + hig[v];
		memset(pre[i], 0, sizeof(int) * (premx[i] + 2));
		for(int x = 1; x <= premx[i - 1]; x++)
			for(int y = 1; y <= hig[v]; y++)
				pre[i][x + y] += pre[i - 1][x] * f[v][y];
	}
	sufmx[m - 1] = hig[edge[u][m - 1]];
	memcpy(suf[m - 1], f[edge[u][m - 1]], sizeof(int) * (sufmx[m - 1] + 2));
	for(int i = m - 2; i >= 1; i--)
	{
		const int v = edge[u][i];
		sufmx[i] = sufmx[i + 1] + hig[v];
		memset(suf[i], 0, sizeof(int) * (sufmx[i] + 2));
		for(int x = 1; x <= sufmx[i + 1]; x++)
			for(int y = 1; y <= hig[v]; y++)
				suf[i][x + y] += suf[i + 1][x] * f[v][y];
	}
	modint sumsum = 0;
	for(int i = 0; i < m; i++)
	{
		const int v = edge[u][i];
		modint* F;
		int mx;
		if(i == 0)
		{
			F = suf[i + 1];
			mx = sufmx[i + 1];
		}
		else if(i == m - 1)
		{
			F = pre[i - 1];
			mx = premx[i - 1];
		}
		else
		{
			F = h;
			mx = sufmx[i + 1] + premx[i - 1];
			memset(h, 0, sizeof(int) * (mx + 2));
			for(int x = 1; x <= premx[i - 1]; x++)
				for(int y = 1; y <= sufmx[i + 1]; y++)
					h[x + y] += pre[i - 1][x] * suf[i + 1][y];
		}
		modint sum = 0;
		for(int x = 1; x <= mx; x++)
			for(int y = 1; y <= hig[v]; y++)
			{
				modint t = F[x] * f[v][y] * inv[x + y] * y;
				f[u][y + 1] += t;
				sum += t;
			}
		ans += (1 - sum) * siz[v];
		sumsum += sum;
	}
	assert(sumsum.nm == 1);
}

void solve()
{
	ans = 0;
	for(int i = 1; i <= n; i++)
		edge[i].clear();
	memset(f, 0, sizeof(f));
	// memset(pre, 0, sizeof(pre));
	// memset(suf, 0, sizeof(suf));
	scanf("%d", &n);
	for(int i = 1, u, v; i < n; i++)
		scanf("%d%d", &u, &v), add(u, v), add(v, u);
	dfs1(1, 0);
	dfs2(1);
	printf("%d\n", ans.nm);
}

void init()
{
	inv[1] = 1;
	for(int i = 2; i < N; i++)
		inv[i] = quick_pow(i, MOD - 2);
}

int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	init();
	int cid, T;
	scanf("%d%d", &cid, &T);
	while(T--)
		solve();
	return 0;
}