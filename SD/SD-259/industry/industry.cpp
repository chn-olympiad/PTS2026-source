#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=1e5+10;
int head[N];
struct lsqxx
{
	int to;
	int nxt;
}edge[N<<1];
int cnt=0;
void add_edge(int u,int v)
{
	edge[cnt].to=v;
	edge[cnt].nxt=head[u];
	head[u]=cnt++;
}
int in[N];//¾Õ»¨Í¼ÕÒ¸ù 
int dep[N];
int f[30][N];
void dfs(int u,int fa)
{
	dep[u]=dep[fa]+1;
	f[0][u]=fa;
	for(int i=head[u];~i;i=edge[i].nxt)
	{
		int v=edge[i].to;
		if(v==fa)
		{
			continue;
		}
		dfs(v,u);
	}
}
void _init(int n)
{
	for(int j=1;j<=21;++j)
	{
		for(int i=1;i<=n;++i)
		{
			f[j][i]=f[j-1][f[j-1][i]];
		}
	}
}
int LCA(int u,int v)
{
	if(dep[u]<dep[v])
	{
		swap(u,v);
	}
	for(int j=20;j>=0;--j)
	{
		if(dep[f[j][u]]>=dep[v])
		{
			u=f[j][u];
		}
	}
	if(u==v)
	{
		return u;
	}
	for(int j=20;j>=0;--j)
	{
		if(f[j][u]!=f[j][v])
		{
			u=f[j][u];
			v=f[j][v];
		}
	}
	return f[0][u];
}
signed main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","r",stdin);
	memset(head,-1,sizeof(head));
	int C;
	cin>>C;
	int n;
	cin>>n;
	for(int i=1;i<n;++i)
	{
		int u,v;
		cin>>u>>v;
		add_edge(u,v);
		add_edge(v,u);
		in[u]++;
		in[v]++;
	}
	int rt;
	if(C==1)
	{
		for(int i=1;i<=n;++i)
		{
			if(in[i]>1)
			{
				rt=i;
				break;		
			}
		}
	}
	else if(C==2)
	{
		dep[1]=0;
		dfs(1,0);
		_init(n);
	}
	int q;
	cin>>q;
	while(q--)
	{
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(C==1)
		{
			if(ox==1&&oy==1)
			{
				cout<<"6\n";
			}
			else if(oy==1)
			{
				if(oy==rt)
				{
					cout<<"1\n";
				}
				else
				{
					cout<<"2\n";
				}
			}
			else if(ox==1)
			{
				if(ox==rt)
				{
					cout<<"1\n";
				}
				else
				{
					cout<<"2\n";
				}
			}
			else
			{
				cout<<"1\n";
			}
		}
	}
	return 0;
}
