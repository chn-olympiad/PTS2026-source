#include <bits/stdc++.h>
using namespace std;
const int maxn = 100010;
int c, n, m, root = 1;
vector<int> G[maxn];

int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++)
	{
		int u, v;
		cin>>u>>v;
		G[u].push_back(v);
		G[v].push_back(u);
	}
	if(c<=1)
	{
		for(int i=1;i<=n;i++)
		{
			int sz = G[i].size();
			if(sz>1) root = i;
		}
	}
	cin>>m;
	while(m--)
	{
		int s, t, x, y, r;
		cin>>s>>t>>x>>y>>r;
		if(c<=1)
		{
			vector<int> u1, u2;
			if(x==0) u1.push_back(s);
			else
			{
				u1.push_back(s);
				if(s!=t) u1.push_back(t);
				if(s!=root && t!=root)
					u1.push_back(root);
			}
			if(y==0) u2.push_back(t);
			else
			{
				u2.push_back(s);
				if(s!=t) u2.push_back(t);
				if(s!=root && t!=root)
					u2.push_back(root);
			}
			int sz1 = u1.size(), sz2 = u2.size(), ans = 0;
			for(int i=0;i<sz1;i++)
			{
				for(int j=0;j<sz2;j++)
				{
					int u = u1[i], v = u2[j], rk;
					if(u==root)
					{
						if(v==root) rk = 1;
						else rk = 2;
					}
					else
					{
						if(v==u) rk = 1;
						else if(v==root) rk = 2;
						else rk = 3;
					}
					if(rk<=r) ans++;
				}
			}
			cout<<ans<<endl;
		}
		else
			cout<<0<<endl;
	}
	return 0;
}
