#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
vector <int> e[N];
int dep[N];
bool vis[N];
int fa[18][N];
void dfs(int u)
{
	vis[u]=1;
	for(size_t i=0;i<e[u].size();i++)
	{
		int v=e[u][i];
		if(vis[v]) continue;
		dep[v]=dep[u]+1;
		fa[0][v]=u;
		dfs(v);
	}
}
int lca(int u,int v)
{
	if(dep[u]<dep[v]) swap(u,v);
	for(int i=17;i>=0;i--)
	{
		if(dep[u]-(1<<i)>=dep[v]) u=fa[i][u];
	}
	if(u==v) return u;
	for(int i=17;i>=0;i--)
	{
		if(fa[i][u]!=fa[i][v]) u=fa[i][u],v=fa[i][v];
	}
	return fa[0][u];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int c;
	cin>>c;
	int n;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	int m;
	cin>>m;
	if(c==1)
	{
		int d;
		for(int i=1;i<=n;i++)
		{
			if(e[i].size()==n-1) d=i;
		}
		for(int i=1;i<=m;i++)
		{
			int x,y,ox,oy,r;
			cin>>x>>y>>ox>>oy>>r;
			if(!ox&&!oy)
			{
				if(x==d)
				{
					if((r>=2)||((r>=1)&&y==d)) cout<<1;
					else cout<<0;
				}
				else
				{
					if(y==d)
					{
						if(r>=2) cout<<1;
						else cout<<0;
					}
					else
					{
						if(r>=3) cout<<1;
						else cout<<0;
					}
				}
			}
			else if(ox&&!oy)
			{
				int ans=0;
				if(x==d)
				{
					ans=1;
					if(r>=2&&y!=d) ans++;
				}
				else
				{
					if(x==y) ans=1;
					else if(y==d)
					{
						ans=1;
						if(r>=2) ans++;
					}
					else
					{
						ans=1;
						if(r>=2) ans++;
						if(r>=3) ans++;
					}
				}
				cout<<ans;
			}
			else if(!ox&&oy)
			{
				int ans=0;
				if(x==d)
				{
					ans=1;
					if(r>=2&&y!=d) ans++;
				}
				else
				{
					if(x==y) ans=1;
					else if(y==d)
					{
						ans=1;
						if(r>=2) ans++;
					}
					else
					{
						ans=1;
						if(r>=2) ans++;
						if(r>=3) ans++;
					}
				}
				cout<<ans;
			}
			else
			{
				int ans=0;
				if(x==d)
				{
					if(y==d) ans=1;
					else
					{
						ans=2;
						if(r>=2) ans+=2;
					}
				}
				else
				{
					if(x==y) ans=1;
					else if(y==d)
					{
						ans=2;
						if(r>=2) ans+=2;
					}
					else
					{
						ans=3;
						if(r>=2) ans+=4;
						if(r>=3) ans+=2;
					}
				}
				cout<<ans;
			}
			cout<<'\n';
		}
	}
	else if(c==2)
	{
		dep[1]=1;
		dfs(1);
		for(int i=1;i<=17;i++)
		{
			for(int j=1;j<=n;j++)
			{
				fa[i][j]=fa[i-1][fa[i-1][j]];
			}
		}
		for(int i=1;i<=m;i++)
		{
			int x,y,ox,oy,r;
			cin>>x>>y>>ox>>oy>>r;
			if(ox&&oy)
			{
				int lc=lca(x,y);
				cout<<dep[x]+dep[y]-dep[lc]-dep[lc]+1;
			}
			else if(ox&&!oy) cout<<1;
			else if(!ox&&oy) cout<<1;
			else
			{
				if(x==y) cout<<1;
				else cout<<0;
			}
			cout<<'\n';
		}
	}
	return 0;
}