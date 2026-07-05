//tieyizhong tangyveyang SN-0061 28103124
#include <bits/stdc++.h>
using namespace std;
int c , n , q , fa[100005][20] , dep[100005];
vector <int> ve[100005];
void dfs (int now , int f)
{
	fa[now][0] = f;
	dep[now] = dep[f] + 1;
	for (int i = 1;i < 20;i ++) fa[now][i] = fa[fa[now][i - 1]][i - 1];
	for (int nxt : ve[now])
		if (nxt != f) dfs (nxt , now);
}
int Find (int x , int y)
{
	if (dep[x] > dep[y]) swap (dep[x] , dep[y]);
	for (int i = 19;i >= 0;i --)
		if (dep[fa[y][i]] >= dep[x]) y = fa[y][i];
	if (x == y) return x;
	for (int i = 19;i >= 0;i --)
		if (fa[x][i] != fa[y][i]) x = fa[x][i] , y = fa[y][i];
	return fa[x][0];
}
int dis (int x , int y)
{
	int t = Find (x , y);
	return dep[x] + dep[y] - dep[t] * 2;
}
int main ()
{
	ios :: sync_with_stdio (false);
	cin.tie (0);
	cout.tie (0);
	freopen ("industry.in" , "r" , stdin);
	freopen ("industry.out" , "w" , stdout);
	cin >> c >> n;
	for (int i = 1;i < n;i ++)
	{
		int x , y;
		cin >> x >> y;
		ve[x].push_back (y);
		ve[y].push_back (x);
	}
	dfs (1 , 1);
	cin >> q;
	while (q --)
	{
		int s , t , ox , oy , r;
		cin >> s >> t >> ox >> oy >> r;
		if (ox == oy && ox == 0 && r == 1) cout << (s == t) << "\n";
		if (ox != oy && r == 1) cout << 1 << "\n";
		if (ox == oy && ox == 1 && r == 1) cout << dis (s , t) + 1 << "\n";
	}
	return 0;
}
