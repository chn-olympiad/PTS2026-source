#include <bits/stdc++.h>
using namespace std;
int c,n,d[200005],q,fa[200005][32],dep[200005];
vector<int>g[200005];
void dfs(int u,int f)
{
	fa[u][0]=f;
	for (int i=1;i<=20;i++)
	{
		fa[u][i]=fa[fa[u][i-1]][i-1];
	}
	dep[u]=dep[f]+1;
	for (int i=0;i<g[u].size();i++)
	{
		int v=g[u][i];
		if (v==f)
			continue;
		dfs(v,u);
	}
}
int LCA(int u,int v)
{
	if (dep[u]<dep[v])
	{
		swap(u,v);
	}
	for (int i=20;i>=0;i--)
	{
		if (dep[u]-(1<<i)>=dep[v])
		{
			u=fa[u][i];
		}
	}
	if (u==v)
	{
		return u;
	}
	for (int i=20;i>=0;i--)
	{
		if (fa[u][i]!=fa[v][i])
		{
			u=fa[u][i];
			v=fa[v][i];
		}
	}
	return fa[u][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c;
	if (c==1)
	{
		cin>>n;
		int x=1;
		for (int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			d[u]++;
			d[v]++;
		}
		for (int i=1;i<=n;i++)
		{
			if (d[i]>1)
			{
				x=i;
			}
		}
		cin>>q;
		while (q--)
		{
			int a,b,o_x,o_y,r;
			cin>>a>>b>>o_x>>o_y>>r;
			if (o_x==0&&o_y==0)
			{
				if (a==b)
				{
					cout<<(r>=1);
				}
				if (a==x&&b!=x)
				{
					cout<<(r>=2);
				}
				if (a!=x&&b==x)
				{
					cout<<(r>=2);
				}
				if (a!=x&&b!=x&&a!=b)
				{
					cout<<(r>=3);
				}
			}
			
			if (o_x==0&&o_y!=0)
			{
				if (a==b)
				{
					cout<<(r>=1);
				}
				if (a==x&&b!=x)
				{
					cout<<(r>=2)+(r>=1);
				}
				if (a!=x&&b==x)
				{
					cout<<(r>=2)+(r>=1);
				}
				if (a!=x&&b!=x&&a!=b)
				{
					cout<<(r>=3)+(r>=2)+(r>=1);
				}
				
			}
			if (o_x!=0&&o_y==0)
			{
				if (a==b)
				{
					cout<<(r>=1);
				}
				if (a==x&&b!=x)
				{
					cout<<(r>=1)+(r>=2);
				}
				if (a!=x&&b==x)
				{
					cout<<(r>=1)+(r>=2);
				}
				if (a!=x&&b!=x&&a!=b)
				{
					cout<<(r>=3)+(r>=2)+(r>=1);
				}
			}
			if (o_x!=0&&o_y!=0)
			{
				if (a==b)
				{
					cout<<(r>=1);
				}
				if (a==x&&b!=x)
				{
					cout<<(r>=2)+(r>=1)+(r>=1);
				}
				if (a!=x&&b==x)
				{
					cout<<(r>=2)+(r>=1)+(r>=1);
				}
				if (a!=x&&b!=x&&a!=b)
				{
					cout<<(r>=3)+(r>=2)+(r>=2)+(r>=1)+(r>=1)+(r>=1);
				}
			}
			cout<<'\n';
		}
	}
	else if (c==2)
	{
		cin>>n;
		for (int i=1,u,v;i<n;i++)
		{
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		dfs(1,0);
		cin>>q;
		while (q--)
		{
			int a,b,o_x,o_y,r;
			cin>>a>>b>>o_x>>o_y>>r;
			if (o_x==0&&o_y==0)
			{
				cout<<0<<'\n';
			}
			if (o_x^o_y)
			{
				cout<<1<<'\n';
			}
			if (o_x&o_y)
			{
				int x=LCA(a,b);
				cout<<dep[a]+dep[b]-dep[x]*2+1<<'\n';
			}
		}
	}
	return 0;
 } 
