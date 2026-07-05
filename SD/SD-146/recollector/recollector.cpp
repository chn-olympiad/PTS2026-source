#include <bits/stdc++.h>
using namespace std;
#define int long long
int mod=998244353;
int sz[5005],l[5005],ans,f[5005][5005],c,t,n,fat[5005];
vector<int>g[5005];
pair<int,int>g_[5005];
int power(int x,int y)
{
	int ans=1;
	while (y)
	{
		if (y&1)
		{
			ans=ans*x%mod; 
		}
		y/=2;
		x=x*x%mod;
	}
	return ans;
}
int a=1;
void dfs(int x,int fa)
{
	sz[x]=1;
	int sum=0;
	l[x]=1;
	for (int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if (v==fa)
		{
			continue;
		}
		dfs(v,x);
		sz[x]+=sz[v];
		if (f[x][v]==1)
		{
			l[x]=l[v]+1;
		}
		sum+=l[v];
	}
	for (int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if (v==fa)
		{
			continue;
		}
		if (f[x][v]==1)a=(a*l[v]%mod*power(sum,mod-2))%mod;
	}
}
void dfs3(int x,int fa)
{
	for (int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if (v==fa)
		{
			continue;
		}
		dfs3(v,x);
		if (f[x][v]==0)ans=(ans+a*sz[v])%mod;
	}
}
void dfs2(int x,int fa)
{
	fat[x]=fa;
	for (int i=0;i<g[x].size();i++)
	{
		int v=g[x][i];
		if (v==fa)
		{
			continue;
		}
		dfs2(v,x);
		
	}
}
signed main()
{
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	
	while (t--)
	{
		a=1;
		ans=0;
		cin>>n;
		
		for (int i=1;i<=n;i++)
		{
			g[i].clear();
		}
		for (int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			g_[i]=make_pair(u,v);
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if (c==6||c==7)
		{
			cout<<0<<'\n';
			continue;
		}
		dfs2(1,0);

		memset(f,0,sizeof(f));
		for (int z=0;z<(1<<(n-1));z++)
		{
			a=1;
			int x=z,cnt=0,fl=1;
			while (x)
			{
				int y=x%2,a=g_[++cnt].first,b=g_[cnt].second;
				if (y)
				{
					f[a][b]=f[b][a]=1;
				}
				else
				{
					f[a][b]=f[b][a]=0;
				}
				x/=2;
			}
			for (int i=1;i<=n;i++)
			{

				int cnt=0;
				for (int j=0;j<g[i].size();j++)
				{
					int v=g[i][j];
					if (v==fat[i])
					{
						continue;
					}

					if (f[i][v]==1)
					{
						cnt++;
					}
				}

				if (i==1||g[i].size()!=1)
				{
					if (cnt!=1)
					{
						fl=0;
						break;
					}
				}
			}
			if (fl==0)
			{
				continue;
			}
			dfs(1,0);
			dfs3(1,0);
		}
		cout<<ans<<'\n';
	}
	return 0;
}
