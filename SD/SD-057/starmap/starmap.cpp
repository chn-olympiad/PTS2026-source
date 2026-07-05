#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
int typ;
const int N = 510;
int g[N][N];
void init(int c, int t) { typ = c; }
int a[N], nn, kk, ans;
bool got;
vector<int> op;
inline void dfs(int x, int cnt)
{
	if (cnt + nn - x + 1 < kk) return;
	if (got) return;
	if (cnt == kk)
	{
		int num = 0;
		for (int i = 1; i < cnt; i++)
			for (int j = i + 1; j <= cnt; j++)
				if (g[a[i]][a[j]]) num++;
		if (num >= cnt * (cnt - 1) / 2 - num) return;
		got = true, ans -= num, ans += cnt * (cnt - 1) / 2 - num;
		for (int i = 1; i <= cnt; i++) op.emplace_back(a[i]);
		for (int i = 1; i <= cnt; i++)
			for (int j = 1; j <= cnt; j++)
				g[a[i]][a[j]] = !g[a[i]][a[j]];
		return;
	}
	dfs(x + 1, cnt), a[cnt + 1] = x, dfs(x + 1, cnt + 1), a[cnt + 1] = 0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v)
{
	nn = n, kk = k, ans = m, op.clear();
	for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) g[i][j] = false;
	for (int i = 0; i < m; i++) g[u[i]][v[i]] = g[v[i]][u[i]] = true;
	while (true)
	{
		got = false, dfs(1, 0);
		if (!got) break;
	}
	report(ans);
	vector<int> temp;
	for (int i : op) 
	{
		temp.emplace_back(i);
		if (temp.size() == k) invert(temp), temp.clear();
	}
}
