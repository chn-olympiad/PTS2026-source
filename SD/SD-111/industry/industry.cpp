#include<bits/stdc++.h>
using namespace std;
const int N=2e5+100; 
int ct,t,n,m,dis[N],fa[N][21],dep[N],du[N],rt;
vector<int>g[N];
int lca(int u,int v)
{
	if(dep[u]<dep[v])swap(u,v);
	for(int i=20;i>=0;--i)if(dep[fa[u][i]]>=dep[v])u=fa[u][i];
	if(u==v)return u;
	for(int i=20;i>=0;--i)
	{
		int fu=fa[u][i],fv=fa[v][i];
		if(fu!=fv)u=fu,v=fv;
	} 
	return fa[u][0];
}
void dfs(int u,int father)
{
	
	dep[u]=dep[father]+1;
	fa[u][0]=father;
	for(int i=1;i<=20;++i)fa[u][i]=fa[fa[u][i-1]][i-1];
	dis[u]=dis[father]+1;
	for(auto v:g[u])
	{
		if(v==father)continue;
		dfs(v,u);
	}
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&ct);
	scanf("%d",&n);
	for(int i=1;i<=n;i++)g[i].clear();
	for(int i=1;i<n;++i)
	{
		int u,v;
		scanf("%d%d",&u,&v);
		g[u].push_back(v);g[v].push_back(u);
		du[u]++,du[v]++;
	}
	if(ct==1)
	{
		for(int i=1;i<=n;i++)if(du[i]==n-1)rt=i;
	}
	dfs(1,0);
	scanf("%d",&m);
	for(int i=1;i<=m;i++)
	{
		int s,t,ox,oy,r;
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		if(ct==1)
		{
			if(s==rt)
			{
				if(t==rt)puts("1");
				else
				{
					if(ox==0&&oy==0)
					{
						if(r==1)puts("0");
						else push("1");
					}
					else if(ox&&oy)
					{
						if(r==1)puts("2");
						else puts("4");
					}
					else
					{
						if(r==1)puts("1");
						else puts("2";)
					}
				}
			}
			else
			{
				if(t==rt)
				{
					if(ox==0&&oy==0)
					{
						if(r==1)puts("0");
						else push("1");
					}
					else if(ox&&oy)
					{
						if(r==1)puts("2");
						else puts("4");
					}
					else
					{
						if(r==1)puts("1");
						else puts("2";)
					}
				}
				else 
				{
					if(ox==0&&oy==0)
					{
						if(r<=2)puts("0");
						else push("1");
					}
					else if(ox&&oy)
					{
						if(r==1)puts("3");
						else if(r==2)puts("7");
						else puts("9");
					}
					else
					{
						if(r==1)puts("1");
						else if(r==2)puts("2");
						else puts("3");
					}
				}
			}
		}
		if(ct==2)
		{
			if(ox==1&&oy==1)
			{
				int x=lca(s,t);
				printf("%d\n",dis[s]+dis[t]-dis[x]*2+1);
			}
			else if(ox==0&&oy==0)
			{
				if(s==t)puts("1");
				else puts("0");
			}
			else puts("1");
		}		
	}

	return 0;
}

