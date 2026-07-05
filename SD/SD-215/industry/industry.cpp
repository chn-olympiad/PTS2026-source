#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
inline int read()
{
	int s = 0, w = 1;char ch = getchar();
	while(!isdigit(ch)){if(ch == '-'){w = -1;}ch = getchar();}
	while(isdigit(ch)) s = s * 10 + ch - 48, ch = getchar();
	return s * w;
}
int op;
int n, q;
vector<int> g[100003];
int f[100003][19];
int u, v, dep[100003];
inline void dfs(int x, int fa)
{
	f[x][0] = fa;
	for(int i : g[x])
	{
		if(i == fa) continue;
		dfs(i, x);
	}
}
inline int lca(int x, int y)
{
	if(dep[x] < dep[y]) swap(x, y);
	for(int i = 18;i >= 0;-- i) if(dep[f[x][i]] >= dep[y]) x = f[x][i];
	if(x == y) return x;
	for(int i = 18;i >= 0;-- i)
	{
		if(f[x][i] != f[y][i]) x = f[x][i], y = f[y][i];
	}
	return f[x][0];
}
inline void solve1()
{
	q = read();
	bool oa, ob;
	int w;
	while(q --)
	{
		u = read(), v = read(), oa = read(), ob = read(), op = read();
		if(oa == 0 && ob == 0)
		{
			if(u == v) puts("1");
			else puts("0");
			continue;
		}
		if(oa == 0 || ob == 0)
		{
			puts("1");
			continue;
		}
		w = lca(u, v);
		cout << dep[u] + dep[v] - dep[w] * 2 + 1 << '\n';
	}
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	op = read(), n = read();
	for(int i = 1;i < n;++ i)
	{
		u = read(), v = read();
		g[u].push_back(v);
		g[v].push_back(u);
	}
	dfs(1, 0);
	for(int j = 1;j <= 18;++ j) for(int i = 1;i <= n;++ i) f[i][j] = f[f[i][j - 1]][j - 1];
	if(op == 2) return solve1(), 0;
	return 0;
}
