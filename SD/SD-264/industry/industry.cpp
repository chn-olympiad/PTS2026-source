#include<bits/stdc++.h>
using namespace std;
int n,c,test,m,fa[100010][30],vis[100010],d[100010];
vector<int> edges[100010];
inline void dfs(int x)
{
	vis[x]=1;
	for(auto y:edges[x]) if(!vis[y])
	{
		d[y]=d[x]+1;
		fa[y][0]=x;
		dfs(y);
	}
}
int LCA(int u,int v)
{
	if(d[u]<d[v]) swap(u,v);
	int z=d[u]-d[v];
	for(int i=0;i<=20;i++) if(z&(1<<i))
		u=fa[u][i];
	if(u==v) return u;
	for(int i=20;i>=0;i--) if(fa[u][i]!=fa[v][i])
		u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
int main()
{
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d",&c);
	test=1;
	for(;test--;)
	{
		scanf("%d",&n);
		for(int i=1;i<=n;i++) edges[i].clear();
		for(int i=1;i<n;i++)
		{
			int u,v;
			scanf("%d%d",&u,&v);
			edges[u].push_back(v);
			edges[v].push_back(u);
		}
		dfs(1);
		scanf("%d",&m);
		int x=-1;
		for(int i=1;i<=n;i++) if(edges[i].size()==n-1)
		{
			x=i;
			break;
		}
		for(int i=1;i<=20;i++)
			for(int j=1;j<=n;j++)
				fa[j][i]=fa[fa[j][i-1]][i-1];
//		printf("%d\n",x);
		for(int i=1;i<=m;i++)
		{
			int u,v,au,av,r;
			scanf("%d%d%d%d%d",&u,&v,&au,&av,&r);
			if(x!=-1)
			{
			vector<int> pa;
			pa.push_back(u);
			if(u!=x&&u!=v) pa.push_back(x);
			if(v!=x&&u!=v) pa.push_back(v);
			int ans=0;
			for(auto y:pa)
				for(auto z:pa) if((au||y==u)&&(av||z==v))
				{
					int pai=1;
					if(y==z) pai=1;
					else if(y==x||z==x) pai=2;
					else pai=3;
					if(pai<=r) ans++;
				}
			printf("%d\n",ans);
			}
			else
			{
			if(au==0&&av==0) printf("%d\n",(u==v));
			else if(au==0||av==0) printf("1\n");
			else printf("%d\n",d[u]+d[v]-2*d[LCA(u,v)]);
			}
		}
	}
	fclose(stdin);
	fclose(stdout);
	return 0;
}
