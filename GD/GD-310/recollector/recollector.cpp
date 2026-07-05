#include <bits/stdc++.h>
using namespace std;
const int N = 5e4+20, mod = 998244353;
int t, n, fa[N], p[N], rr[N], pf[N];
vector<int> g[N];
struct node{
	int p, d;
	node(int a, int b):p(a), d(b){}
};
vector<node> sl[N];
void init()
{
	for(int i = 1; i <= n; i++)
	{
		p[i] = 0;
		g[i].clear();
		sl[i].clear();
	}
}
long long quickrow(long long aa, int bb)
{
	long long A = 1;
	while(bb)
	{
		if(bb&1)
			A = A*aa%mod;
		aa = aa*aa%mod;
		bb >>= 1;
	}
	return A;
}
void js(int u, int i, long long pp, int sum)
{
	if(i == g[u].size())
	{
		for(int j = 0; j < g[u].size(); j++)
		{
			int v = g[u][j];
			if(v == fa[u])
				continue;
			p[v] = (p[v]+pp*(sl[v][rr[j]].d*quickrow(sum, mod-2)%mod))%mod;
		}
		return;
	}
	int v = g[u][i];
	if(v == fa[u])
		return js(u, i+1, pp, sum), void();
	for(int j = 0; j < sl[v].size(); j++)
	{
		rr[i] = j;
		js(u, i+1, pp*sl[v][j].p%mod, sum+sl[v][j].d);
	}
}
void dfs1(int u)
{
	if(g[u].size() == 1)
		sl[u].emplace_back(1, 1);
	for(auto v:g[u])
	{
		if(v == fa[u])
			continue;
		fa[v] = u;
		dfs1(v);
	}
	js(u, 0, 1, 0);
	int sum = 0;
	for(auto v:g[u])
	{
		if(v == fa[u])
			continue;
		sum = (sum+p[v])%mod;
		for(int i = 0; i < sl[v].size(); i++)
			sl[u].emplace_back((long long)sl[v][i].p*p[v]%mod, sl[v][i].d+1);
	}
	for(auto v:g[u])
	{
		if(v == fa[u])
			continue;
		pf[v] = (sum-p[v]+mod)%mod;
	}
}
int dfs2(int u, long long e)
{
	int ee = (e*p[u]+(e+1)*pf[u])%mod, se = ee;
	for(auto v:g[u])
	{
		if(v == fa[u])
			continue;
		se = (se+dfs2(v, ee))%mod;
	}
	return se;
}
int main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	scanf("%d%d", &t, &t);
	while(t--)
	{
		scanf("%d", &n);
		init();
		for(int i = 1, u, v; i < n; i++)
		{
			scanf("%d%d", &u, &v);
			g[u].emplace_back(v);
			g[v].emplace_back(u);
		}
		dfs1(1);
		printf("%d\n", dfs2(1, 0));
	}
	return 0;
}
