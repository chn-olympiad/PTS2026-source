// recollector

#include <bits/stdc++.h>

#define int long long
#define lnt long long

using namespace std;

const lnt P = 998244353;

inline lnt qpow(lnt a, lnt t = P - 2)
{
	a = a % P;
	lnt c = 1;
	while (t)
	{
		if (t & 1)
			c = c * a % P;
		a = a * a % P;
		t = t / 2;
	}
	return c;
}

const int N = 5e3 + 5;

int c, T, n;

vector <int> g[N];

int siz[N];
int dep[N], len[N];

void dfs_init(int u, int fa)
{
	siz[u] = 1;
	dep[u] = len[u] = dep[fa] + 1;
	for (int i = 0; i < g[u].size(); i ++)
	{
		int v = g[u][i];
		if (v == fa)
			continue;
		dfs_init(v, u);
		siz[u] = siz[u] + siz[v];
		len[u] = max(len[u], len[v]);
	}
}

lnt f[N][N], h[N][N];

void dfs_calc(int u, int fa)
{
	if (g[u].size() == 1 && g[u][0] == fa)
	{
		f[u][0] = 1;
		h[u][1] = 1;
		return;
	}
	f[u][0] = 1;
	for (int i = 0; i < g[u].size(); i ++)
	{
		int v = g[u][i];
		if (v == fa)
			continue;
		dfs_calc(v, u);
		for (int k = siz[u] - 1; k >= 0; k --)
		{
			f[u][k] = 0;
			for (int j = 1; j <= min(len[v] - dep[u], k); j ++)
				f[u][k] = (f[u][k] + f[u][k - j] * h[v][j] % P) % P;
		}
	}
	for (int i = 0; i < g[u].size(); i ++)
	{
		int v = g[u][i];
		if (v == fa)
			continue;
		for (int k = siz[u] - 1; k >= 1; k --)
			for (int j = 1; j <= min(len[v] - dep[u], k); j ++)
				h[u][j + 1] = (h[u][j + 1] + h[v][j] * f[u][k] % P * j % P * qpow(k) % P) % P;
	}
}

lnt t[N];

void dfs_last(int u, int fa)
{
	for (int i = 0; i < g[u].size(); i ++)
	{
		int v = g[u][i];
		if (v == fa)
			continue;
		t[v] = 0;
		for (int k = siz[u] - 1; k >= 1; k --)
			for (int j = 1; j <= min(len[v] - dep[u], k); j ++)
				t[v] = (t[v] + (k - j) % P * qpow(k) % P * f[u][k] % P * h[v][j] % P) % P;
		t[v] = (t[v] + t[u] + P) % P;
		dfs_last(v, u);
	}
}

inline void init()
{
	for (int i = 0; i <= n; i ++)
	{
		g[i].clear();
		dep[i] = len[i] = siz[i] = t[i] = 0;
	}
	for (int i = 0; i <= n; i ++)
		for (int j = 0; j <= n; j ++)
			f[i][j] = h[i][j] = 0;
	cin >> n;
	for (int i = 1; i <  n; i ++)
	{
		int u, v;
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
}

inline void work()
{
	dfs_init(1, 0);
	dfs_calc(1, 0);
	dfs_last(1, 0);
	
	lnt ans = 0;
	for (int i = 1; i <= n; i ++)
		ans = (ans + t[i]) % P;
	printf("%lld\n", ans);
	
//	for (int i = 0; i <= n; i ++)
//		for (int j = 0; j <= n; j ++)
//			clog << i << " " << j << ": " << f[i][j] << " " << h[i][j] << endl;
//	clog << endl;

	for (int i = 1; i <= n; i ++)
		clog << i << ": " << t[i] << endl;
	clog << endl;
}

signed main()
{	
	clog << qpow(3) * 1 % P << endl;
	clog << qpow(3) * 2 % P << endl;
	clog << qpow(6) * 5 % P << endl;
	clog << endl;

	freopen("recollector.in" , "r", stdin);
	freopen("recollector.out", "w", stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	
	cin >> c >> T;
	while (T --)
	{
		init();
		work();
	}
	
	return 0;
}
