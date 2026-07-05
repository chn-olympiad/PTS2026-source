#include <bits/stdc++.h>
using namespace std;
const int N = 207;
int c, n, m, in[N * 500];
vector<int> vt[N * 500];
int fa[N][N];
void dfs(int root, int u, int f)
{
	fa[root][u] = f;
	for (int v : vt[u])
		if (v != f)
			dfs(root, v, u);
}
int chk(int root, int a, int b)
{
	vector<int> p1, p2;
	p1.clear(), p2.clear();
	for (int i : vt[a])
		if (i != fa[root][a])
			p1.push_back(i);
	for (int i : vt[b])
		if (i != fa[root][b])
			p2.push_back(i);
	if (!p2.size() && !p1.size())
		return 0;
	if (!p2.size())
		return 1;
	if (!p1.size())
		return -1;
	sort(p1.begin(), p1.end(), [&](int x, int y) {return chk(root, x, y) == 1;});
	sort(p2.begin(), p2.end(), [&](int x, int y) {return chk(root, x, y) == 1;});
	for (int j = 0; j < p2.size() && j < p1.size(); j++)
	{
		int x = p1[j], y = p2[j];
		int t = chk(root, x, y);
		if (t)
			return t;
	}
	if (p1.size() == p2.size())
		return 0;
	if (p1.size() > p2.size())
		return 1;
	if (p1.size() > p2.size())
		return -1;
}
int f[N * 500], dis[N * 500], sz[N * 500], top[N * 500], son[N * 500];
void dfs1(int u, int pa)
{
	f[u] = pa;
	dis[u] = dis[pa] + 1;
	sz[u] = 1;
	for (int v : vt[u])
	{
		if (v == pa)
			continue;
		dfs1(v, u);
		sz[u] += sz[v];
		if (sz[son[u]] < sz[v])
			son[u] = v;
	}
}
void dfs2(int u, int tp)
{
	top[u] = tp;
	if (son[u])
		dfs2(son[u], tp);
	for (int v : vt[u])
	{
		if (v == f[u] || v == son[u])
			continue;
		dfs2(v, v);
	}
}
int lca(int x, int y)
{
	while (top[x] != top[y])
	{
		if (dis[top[x]] < dis[top[y]])
			swap(x, y);
		x = f[top[x]];
	}
	return (dis[x] < dis[y] ? x : y);
}
int len(int x, int y)
{
	return dis[x] + dis[y] - 2 * dis[lca(x, y)];
}
signed main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	if (c == 1)
	{
		for (int i = 1, u, v; i < n; i++)
			cin >> u >> v, in[u]++, in[v]++;
		cin >> m;
		for (int i = 1; i <= m; i++)
		{
			int x, y, ox, oy, t;
			cin >> x >> y >> ox >> oy >> t;
			if (!(ox + oy))
			{
				if (x == y)
					cout << 1 << "\n";
				else if (in[x] == n - 1 || in[y] == n - 1)
					cout << (t >= 2) << "\n";
				else
					cout << (t >= 3) << "\n";
			}
			else if (!(ox * oy))
			{
				if (x == y)
					cout << 1 << "\n";
				else if (in[x] == n - 1 || in[y] == n - 1)
					cout << ((t >= 2) + 1) << "\n";
				else
					cout << min(t, 3) << "\n";
			}
			else
			{
				if (x == y)
					cout << 1 << "\n";
				else if (in[x] == n - 1 || in[y] == n - 1)
					cout << (2 + 2 * (t >= 2)) << "\n";
				else
					cout << (3 + 4 * (t >= 2) + 2 * (t >= 3)) << "\n";
			}
		}
	}
	else if (c == 2)
	{
		for (int i = 1, u, v; i < n; i++)
			cin >> u >> v, vt[u].push_back(v), vt[v].push_back(u);
		dfs1(1, 0);
		dfs2(1, 1);
		cin >> m;
		for (int i = 1; i <= m; i++)
		{
			int x, y, ox, oy, t;
			cin >> x >> y >> ox >> oy >> t;
			if (ox * oy)
				cout << len(x, y) + 1 << "\n";
			else if (ox + oy)
				cout << 1 << "\n";
			else
				cout << (x == y) << "\n";
		}
	}
	else
	{
		for (int i = 1, u, v; i < n; i++)
			cin >> u >> v, vt[u].push_back(v), vt[v].push_back(u);
		for (int i = 1; i <= n; i++)
			dfs(i, i, 0);
		cin >> m;
		for (int i = 1; i <= m; i++)
		{
			int x, y, ox, oy, t, sum = 1;
			cin >> x >> y >> ox >> oy >> t;
			for (int j = 1; j <= n; j++)
				sum += (chk(x, y, j) == -1);
			cout << (sum <= t) << "\n";
		}
	} 
}
