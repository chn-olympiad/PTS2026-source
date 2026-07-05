#include "starmap.h"
#include <bits/stdc++.h>
using namespace std;
const int N = 505 , inf = 1e9 + 7;
int c , t , n , m , k;
bool vis[N][N];
void init(int x, int y) {
	c = x , t = y;
    return;
}
vector <int> p , q;
int mx = 0;
void dfs (int i , int cnt)
{
	if (i == n + 1)
	{
		if (cnt == k)
		{
			int cc = 0;
			for (int i = 0;i < k;i ++)
				for (int j = i + 1;j < k;j ++)
				{
					if (vis[p[i]][p[j]])
						cc --;
					else cc ++;
				}
			if (mx < cc) mx = cc , q = p;
		}
		return ;
	}
	if (cnt + n - i >= k) dfs (i + 1 , cnt);
	if (cnt < k)
	{
		p[cnt] = i;
		dfs (i + 1 , cnt + 1);
	}
}
vector <int> g[N] , del;
void starmap(int x, int y, int z, int tt, std::vector<int> u,std::vector<int> v) {
	n = x , m = y , k = z;
	memset (vis , 0 , sizeof vis);
	for (int i = 0;i < m;i ++) vis[u[i]][v[i]] = vis[v[i]][u[i]] = 1;
	p.clear ();
	for (int i = 0;i < k;i ++) p.push_back (0);
    while (tt --)
    {
    	mx = -inf;
    	dfs (1 , 0);
    	if (mx < 0) break;
    	for (int i = 0;i < k;i ++)
			for (int j = 0;j < k;j ++)
				if (i != j)
					vis[q[i]][q[j]] = vis[q[j]][q[i]] = !vis[q[i]][q[j]];
	}
	int ans = 0;
	for (int i = 1;i <= n;i ++)
		for (int j = i + 1;j <= n;j ++)
				ans += vis[i][j];
	report (ans);
}
