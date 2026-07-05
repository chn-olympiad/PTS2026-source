/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
*/
#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5 , M = 1e5 + 5;
int cid , n , m , id[N] , rk[N];
vector <int> p[N] , g[N];
short cmp_ (int x , int y)
{
	if (!p[x].size () && !p[y].size ()) return 0;
	if (!p[x].size ()) return -1;
	if (!p[y].size ()) return 1;
	int len = min (p[x].size () , p[y].size ());
	for (int i = 0;i < len;i ++)
	{
		short w = cmp_ (p[x][i] , p[y][i]);
		if (w) return w;
	}
	return p[x].size () > p[y].size () ? 1 : (p[x].size () == p[y].size () ? 0 : -1);
}
bool cmp (int x , int y) {return cmp_ (x , y) == 1;}
void dfs (int u , int fa)
{
	for (int v : g[u]) if (v != fa) dfs (v , u) , p[u].push_back (v);
	sort (p[u].begin () , p[u].end () , cmp);
}
vector <int> que[N];
struct que
{
	int t , r , ans;
} a[M];
signed main ()
{
	freopen ("industry.in" , "r" , stdin);
	freopen ("industry.out" , "w" , stdout);
	ios::sync_with_stdio (0);
	cin.tie (0) , cout.tie (0);
	cin >> cid >> n;
	for (int i = 1;i < n;i ++)
	{
		int u , v;
		cin >> u >> v;
		g[u].push_back (v);
		g[v].push_back (u);
	}
	cin >> m;
	for (int i = 1;i <= m;i ++)
	{
		int s , t , o , r;
		cin >> s >> t >> o >> o >> r;
		a[i] = {t , r , 0};
		que[s].push_back (i);
	}
	for (int i = 1;i <= n;i ++) if (que[i].size ())
	{
		for (int j = 1;j <= n;j ++) p[j].clear ();
		dfs (i , 0);
		for (int j = 1;j <= n;j ++) id[j] = j;
		sort (id + 1 , id + n + 1 , cmp);
		int cc = 0;
		for (int j = 1;j <= n;j ++)
		{
			if (j == 1 || cmp_ (id[j] , id[j - 1]) == -1) cc ++;
			rk[id[j]] = cc;
		}
		for (int j : que[i])
			a[j].ans = rk[a[j].t] <= a[j].r;
	}
	for (int i = 1;i <= m;i ++) cout << a[i].ans << '\n';
	return 0;
}
