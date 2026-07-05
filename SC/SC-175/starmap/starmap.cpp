#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;

const int N = 15;

int ans, ansc;
bool flag;
bool st[N][N];
vector<int> tmp[N], ansv[N];
bitset<N> b;
map<vector<int>, bool> mp;

void init(int c, int t)
{
	if (c >= 1 && c <= 2) flag = 1; // n <= 8
	else if (c >= 3 && c <= 4) flag = 2; // n <= 18
}

int calc(int n)
{
	int cnt = 0;
	for (int i = 1; i <= n; i++)
		for (int j = i + 1; j <= n; j++)
			cnt += st[i][j];
	return cnt;
}

void dfs(int n, int k, int u, int cnt, vector<int> v[N], bitset<N> vis)
{
	if (cnt > k) cnt -= n, u++;
	if (u > n * (n - 1) / 2) return;
	if (cnt == 0)
	{
		if (mp[v[u]]) return;
		for (int i = 1; i <= n; i++)
			vis[i] = 0;
		for (int i = 0; i < v[u].size(); i++)
			for (int j = 0; j < v[u].size(); j++)
				st[v[u][i]][v[u][j]] ^= 1;
		int res = calc(n);
		if (res > ans)
		{
			res = ans, ansc = u;
			for (int i = 0; i < u; i++)
				ansv[i] = v[i];
		}
	}
	for (int i = 1; i <= n; i++)
	{
		if (!vis[i])
		{
			vis[i] = 1;
			v[u].push_back(i);
			if (cnt == n) mp[v[u]] = 1;
			dfs(n, k, u, cnt + 1, v, vis);
			if (cnt == n) mp[v[u]] = 0;
			v[u].pop_back();
			vis[i] = 0;
		}
	}
}

void starmap(int n, int m, int k, int p, vector<int> u, vector<int> v)
{
	for (int i = 0; i < m; i++)
		st[u[i]][v[i]] = 1;
	if (flag == 1)
	{
		dfs(n, k, 0, 0, tmp, b);
		for (int i = 1; i <= ansc; i++)
			invert(ansv[i]);
		report(ans);
	}
}