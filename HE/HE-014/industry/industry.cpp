#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 1;
int C, n, m, fa[N][20], dep[N];
vector<int> g[N];
void DFS(int u, int pa)
{
	fa[u][0] = pa;
	dep[u] = dep[pa] + 1;
	for (int i = 1; i < 20; i++)
		fa[u][i] = fa[fa[u][i - 1]][i - 1];
	for (int v: g[u])
	{
		if (v == pa) continue;
		DFS(v, u);
	}
}
int LCA(int u, int v)
{
	if (dep[u] < dep[v]) swap(u, v);
	for (int i = 19; ~i; i--)
		if (dep[fa[u][i]] >= dep[v])
			u = fa[u][i];
	if (u == v) return u;
	for (int i = 19; ~i; i--)
		if(fa[u][i] != fa[v][i])
			u = fa[u][i], v = fa[v][i];
	return fa[u][0]; 
}
int Dist(int u, int v)
{
	return dep[u] + dep[v] - 2 * dep[LCA(u, v)];
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> C >> n;
	for (int i = 1, u, v; i < n; i++)
	{
		cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	cin >> m;
	if (C == 1)
	{
		int c = 0;
		for (int i = 1; i <= n; i++)
			if (g[i].size() > 1)
			{
				c = i;
				break;
			}
		if (!c) c = 1;
		while (m--)
		{
			int s, t, o1, o2, r;
			cin >> s >> t >> o1 >> o2 >> r;
			if (s == t)
				cout << 1 << endl;
			else if (!o1 && !o2)
			{
				if (s == c || t == c)
					cout << (r >= 2 ? 1 : 0) << endl;
				else cout << (r >= 3 ? 1 : 0) << endl;
			}
			else if ((o1 || o2) && !(o1 && o2))
			{
				if (s == c || t == c)
					cout << (r >= 2 ? 2 : 1) << endl;
				else cout << (r >= 3 ? 3 : (r >= 2 ? 2 : 1)) << endl;
			}
			else
			{
				if (s == c || t == c)
					cout << (r >= 2 ? 4 : 2) << endl;
				else cout << (r >= 3 ? 9 : (r >= 2 ? 7 : 3)) << endl;
			}
		}
	}
	if (C == 2)
	{
		DFS(1, 0);
		while (m--)
		{
			int s, t, o1, o2, r;
			cin >> s >> t >> o1 >> o2 >> r;
			if (!o1 && !o2)
				cout << (s == t ? 1 : 0) << endl;
			else if ((o1 || o2) && !(o1 && o2))
				cout << 1 << endl;
			else cout << Dist(s, t) + 1 << endl;
		}
	}
	return 0;
}
