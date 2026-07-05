#include <iostream>
#include <algorithm>
#include <vector>
#include <cstdio>
using namespace std;
long long c, n, u, v, ht, d[100005], dep[100005], st[100005][20], f[100005], cmps, cmpf, q[100005], m, lsts, s, t, r;
bool ox, oy;
vector <int> tree[100005], di[100005];
int cmp(int x, int y)
{
	if (d[x] > d[y])
	{
		return 1;
	}
	if (d[x] < d[y])
	{
		return -1;
	}
	for (int i = 0;i < (int)min(tree[x].size(), tree[y].size());i++)
	{
		if (tree[x][i] == f[x] || tree[y][i] == f[y])
		{
			continue;
		}
		int ret = cmp(tree[x][i], tree[y][i]);
		if (ret)
		{
			return ret;
		}
	}
	if (tree[x].size() > tree[y].size())
	{
		return 1;
	}
	if (tree[x].size() < tree[y].size())
	{
		return -1;
	}
	return 0;
}
bool cmpp(int x, int y)
{
	if (x == cmps)
	{
		return 0;
	}
	if (y == cmps)
	{
		return 1;
	}
	return cmp(x, y) == 1;
}
void dfs(int nowi, int lsti)
{
	for (int i = 1;i <= __lg(dep[nowi]);i++)
	{
		st[nowi][i] = st[st[nowi][i - 1]][i - 1];
	}
	d[nowi] = 1;
	for (int v : tree[nowi])
	{
		if (v == lsti)
		{
			continue;
		}
		f[v] = nowi;
		dep[v] = dep[nowi] + 1;
		st[v][0] = nowi;
		dfs(v, nowi);
		d[nowi] = max(d[nowi], d[v] + 1);
	}
	di[d[nowi]].emplace_back(nowi);
	cmps = lsti;
	cmpf = nowi;
	sort(tree[nowi].begin(), tree[nowi].end(), cmpp);
}
int lca(int a, int b)
{
	if (dep[a] < dep[b])
	{
		swap(a, b);
	}
	for (int i = __lg(dep[a]);i >= 0;i--)
	{
		if (dep[st[a][i]] < dep[b])
		{
			continue;
		}
		a = st[a][i];
	}
	if (a == b)
	{
		return a;
	}
	for (int i = __lg(dep[a]);i >= 0;i--)
	{
		if (st[a][i] == st[b][i])
		{
			continue;
		}
		a = st[a][i];
		b = st[b][i];
	}
	return st[a][0];
}
int main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for (int i = 1;i < n;i++)
	{
		cin >> u >> v;
		tree[u].emplace_back(v);
		tree[v].emplace_back(u);
	}
	if (c == 1)
	{
		for (int i = 1;i <= n;i++)
		{
			if ((int)tree[i].size() == n - 1)
			{
				ht = i;
				break;
			}
		}
	}
	else if (c == 2)
	{
		dep[1] = 1;
		dfs(1, 0);
		cin >> m;
		while (m--)
		{
			cin >> s >> t >> ox >> oy >> r;
			if (ox && oy)
			{
				cout << dep[s] + dep[t] - 2 * dep[lca(s, t)] + 1 << "\n";
			}
			else
			{
				cout << (t == s || ox || oy) << "\n";
			}
		}
		return 0;
	}
	cin >> m;
	while (m--)
	{
		cin >> s >> t >> ox >> oy >> r;
		if (c == 1)
		{
			if (s == ht)
			{
				if (t == s)
				{
					cout << "1\n";
				}
				else
				{
					if (ox)
					{
						if (oy)
						{
							cout << 2 + (r >= 2) * 2 << "\n";
						}
						else
						{
							cout << 1 + (r >= 2) << "\n";
						}
					}
					else
					{
						if (oy)
						{
							cout << 1 + (r >= 2) << "\n";
						}
						else
						{
							cout << (r >= 2) << "\n";
						}
					}
				}
			}
			else
			{
				if (t == s)
				{
					cout << "1\n";
				}
				else if (t == ht)
				{
					if (ox)
					{
						if (oy)
						{
							cout << 2 + (r >= 2) * 2 << "\n";
						}
						else
						{
							cout << 1 + (r >= 2) << "\n";
						}
					}
					else
					{
						if (oy)
						{
							cout << 1 + (r >= 2) << "\n";
						}
						else
						{
							cout << (r >= 2) << "\n";
						}
					}
				}
				else
				{
					if (ox)
					{
						if (oy)
						{
							cout << 3 + (r >= 2) * 4 + (r >= 3) * 2 << "\n";
						}
						else
						{
							cout << 1 + (r >= 2) + (r >= 3) << "\n";
						}
					}
					else
					{
						if (oy)
						{
							cout << 1 + (r >= 2) + (r >= 3) << "\n";
						}
						else
						{
							cout << (r >= 3) << "\n";
						}
					}
				}
			}
		}
		else if (!ox && !oy)
		{
			for (int i = 1;i <= d[lsts];i++)
			{
				di[i].clear();
			}
			lsts = s;
			dfs(s, 0);
			for (int i = 1;i <= d[s];i++)
			{
				q[i] = q[i - 1] + di[i].size();
			}
			int nowr = q[d[s]] - q[d[t]] + 1;
			for (int i : di[d[t]])
			{
				if (cmp(i, t) == 1)
				{
					nowr++;
				}
			}
			cout << (nowr <= r) << "\n";
		}
	}
	return 0;
} 
