#include <bits/stdc++.h>
using namespace std;
#define int long long
int c, n, m, g, dg[1000005];
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("industry.in", "r", stdin);
	freopen("industry.out", "w", stdout);
	cin >> c >> n;
	for(int i = 1; i < n; i++)
	{
		int u, v;
		cin >> u >> v;
		dg[u]++;
		dg[v]++;
	}
	cin >> m;
	for(int i = 1; i <= n; i++)
		if(dg[i] == n-1) g = i;
	while(m--)
	{
		int s, t, ox, oy, r;
		cin >> s >> t >> ox >> oy >> r;
		if(s == t)
		{
			cout << (r==n) << '\n';
			continue;
		} 
		if(s != g && t != g)
		{
			if(ox == 0)
			{
				if(oy == 0) cout << (r==n) << '\n';
				else cout << 1+(r==n)+(r==n||r==n-1) << '\n'; 
			}
			else
			{
				if(oy == 0) cout << 1+(r==n)+(r==n||r==n-1) << '\n';
				else cout << 1+(r==n)+(r==n||r==n-1)+2+(r==n)+1+(r==n)+(r==n||r==n-1) << '\n';
			}
			continue;
		}
		if(ox == 0)
		{
			if(oy == 0) cout << 1 << '\n';
			else cout << 1+(r==n) << '\n';
		}
		else
		{
			if(oy == 0) cout << (r==n)+1 << '\n';
			else cout << (r==n)+(r==n)+1+(r==n||r==n-1) << '\n';
		}
	}
	return 0;
}

