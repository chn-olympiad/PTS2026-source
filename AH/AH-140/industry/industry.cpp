#include<bits/stdc++.h>
using namespace std;
#define int long long
vector<int> g[100001];
int fa[100001][21],depth[100001],in[100001];
inline void dfs(int u,int f)
{
	fa[u][0]=f;
	int t=2,j=1;
	while(t<=depth[u])
		fa[u][j]=fa[fa[u][j-1]][j-1],j++,t=t*2;
	for(auto v:g[u])
	{
		if(v!=f)
			depth[v]=depth[u]+1,dfs(v,u);
	}
}
inline int LCA(int u,int v)
{
	if(depth[u]<depth[v])
		swap(u,v);
	int ch=depth[u]-depth[v],j=0;
	while(ch)
	{
		if(ch&1)
			u=fa[u][j];
		ch>>=1,j++;
	}
	if(u==v)
		return u;
	int c=log2(depth[u]);
	for(int i=c;i>=0;i--)
	{
		if(fa[u][i]!=fa[v][i])
			u=fa[u][i],v=fa[v][i];
	}
	return fa[u][0];
}
inline int dis(int u,int v)
{
	int s=depth[u]+depth[v]-2*depth[LCA(u,v)];
	return s;
}
signed main()
{
	ios::sync_with_stdio(false);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	int n;
	cin>>n;
	for(int i=1;i<n;i++)
	{
		int u,v;
		cin>>u>>v;
		g[u].push_back(v),g[v].push_back(u),in[u]++,in[v]++;
	}
	dfs(1,0);
	if(c==1)
	{
		int r=0;
		for(int i=1;i<=n;i++)
		{
			if(in[i]==n-1)
			{
				r=i;
				break;
			}
		}
		int m;
		cin>>m;
		while(m--)
		{
			int x,y,opx,opy,ra;
			cin>>x>>y>>opx>>opy>>ra;
			int f;
			if(x==y)
			{
				cout<<"1\n";
				continue;
			}
			if(x==r||y==r)
				f=2;
			else
				f=3;
			if(ra>=3)
			{
				if(opx+opy==0)
					cout<<"1\n";
				if(opx+opy==1)
					cout<<f<<"\n";
				if(opx+opy==2)
				{
					int s=f*f;
					cout<<s<<"\n";
				}
			}
			if(ra==1)
			{
				if(opx+opy==0)
					cout<<"0\n";
				if(opx+opy==1)
					cout<<"1\n";
				if(opx+opy==2)
					cout<<f<<"\n";
			}
			if(ra==2)
			{
				if(opx+opy==0)
				{
					if(x==r||y==r)
						cout<<"1\n";
					else
						cout<<"0\n";
				}
				if(opx+opy==1)
					cout<<"2\n";
				if(opx+opy==2)
				{
					if(f==2)
						cout<<"4\n";
					else
						cout<<"7\n";
				}
			}
		}
		return 0;
	}
	if(c==2)
	{
		int m;
		cin>>m;
		while(m--)
		{
			int x,y,opx,opy,ra;
			cin>>x>>y>>opx>>opy>>ra;
			int d=dis(x,y)+1;
			if(opx+opy==0)
			{
				if(x==y)
					cout<<"1\n";
				else
					cout<<"0\n";
			}
			if(opx+opy==1)
				cout<<"1\n";
			if(opx+opy==2)
				cout<<d<<"\n";
		}
		return 0;
	}
	return 0;
}
