#include<bits/stdc++.h>
#define int long long
#define vc vector
#define psbk push_back
using namespace std;
int testid, n, m, rt;
vc<int> e[100005];
int f(int x, int y)
{
	if(x == rt)
	{
		return y == rt ? 1 : 2;
	}
	return y == x ? 1 : (y == rt ? 2 : 3);
}
vc<int> gpath(int x, int y)
{
	if(x == rt && y == rt)
	{
		return {rt};
	}
	if(y == rt)
	{
		swap(x, y);
	}
	if(x == rt)
	{
		return {rt, y};
	}
	return {x, rt, y};
}
signed main()
{
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> testid >> n;
	for(int i=1;i<n;i++)
	{
		int u, v;
		cin >> u >> v;
		e[u].psbk(v); e[v].psbk(u);
	}
	for(int i=1;i<=n;i++)
	{
		if(e[i].size() == n - 1)
		{
			rt = i;
		}
	}
	cin >> m;
	while(m--)
	{
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if(testid == 1)
		{
			vc<int> X = (ox ? gpath(s, t) : vc<int>(1, s)), Y = (oy ? gpath(s, t) : vc<int>(1, t));
			int ans = 0;
			for(int i : X)
			{
				for(int j : Y)
				{
					ans += (f(i, j) <= r);
				}
			}
			cout << ans << endl;
		}
	}
	return 0;
}
