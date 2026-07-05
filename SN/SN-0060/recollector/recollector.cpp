#include<bits/stdc++.h>

using namespace std;

#define N 5005
#define int long long
#define mod 998244353

int n, ans, d[N], fa[N], son[N], l[N], P, PP, s[N];
vector<int> g[N];

int qpow(int a, int b)
{
	int ans = 1;
	while(b)
	{
		if(b & 1)ans = ans * a % mod;
		a = a * a % mod, b >>= 1; 
	}
	return ans % mod;
}

void dfs1(int u, int father)
{
	fa[u] = father;
	for(auto v : g[u])if(v != fa[u])dfs1(v, u);
}
void dfs3(int u)
{
	l[u] = s[u] = 0;
	if(g[u].size() == 1 && u != 1)
	{
		l[u] = 1;
		return;
	}
	int sum = 0;
	for(auto v : g[u])if(v != fa[u])dfs3(v), sum += l[v];
	P = P * l[son[u]] % mod * qpow(sum, mod - 2) % mod;
	l[u] = l[son[u]] + 1; 
}
void dfs4(int u)
{
	for(auto v : g[u])
		if(v != fa[u])
		{
			if(v == son[u])s[v] = s[u];
			else s[v] = s[u] + 1;
			dfs4(v);
		}
}
void dfs2(int u)
{
	if(u == n + 1)
	{
		P = 1;
		dfs3(1), dfs4(1);
		int sum = 0;
		for(int i = 1; i <= n; i++)sum = (sum + s[i]) % mod;
		sum = sum * P % mod;
		ans = (ans + sum) % mod;
		return;
	}
	son[u] = 0;
	if(g[u].size() == 1 && u != 1)
	{
		dfs2(u + 1);
		return;
	}
	for(auto v : g[u])
		if(v != fa[u])son[u] = v, dfs2(u + 1);
}



signed main()
{
	freopen("recollector.in", "r", stdin);
	freopen("recollector.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	int c, t;
	cin >> c >> t;
	while(t--)
	{
		cin >> n;
		int u, v;
		for(int i = 1; i < n; i++)cin >> u >> v, g[u].push_back(v), g[v].push_back(u), d[u]++, d[v]++;
		int flag = 1;
		if(d[1] != 1 || d[n] != 1)flag = 0;
		for(int i = 2; i < n; i++)if(d[i] != 2)flag = 0;
		if(flag)
		{
			cout << "0\n";
			continue;
		}
		dfs1(1, 0); 
		ans = 0;
		dfs2(1);
		cout << ans << "\n";
		for(int i = 1; i <= n; i++)g[i].clear();
	}
	return 0;
} 
/*
0 1
19
5 18
15 2
6 13
12 1
2 8
19 18
7 19
18 14
19 17
6 2
16 19
15 5
12 10
11 3
10 9
4 12
8 12
11 12
*/
